#include "VeilMailHttpClient.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

FVeilMailHttpClient::FVeilMailHttpClient(const FString& InApiKey, const FString& InBaseUrl, int32 InTimeoutSeconds)
    : ApiKey(InApiKey)
    , BaseUrl(InBaseUrl.TrimEnd(TEXT("/")))
    , TimeoutSeconds(InTimeoutSeconds)
{
}

void FVeilMailHttpClient::Request(EVeilMailHttpMethod Method, const FString& Path, const FString& Body, TFunction<void(FVeilMailResponse)> OnComplete)
{
    FString Verb;
    switch (Method)
    {
        case EVeilMailHttpMethod::GET: Verb = TEXT("GET"); break;
        case EVeilMailHttpMethod::POST: Verb = TEXT("POST"); break;
        case EVeilMailHttpMethod::PUT: Verb = TEXT("PUT"); break;
        case EVeilMailHttpMethod::PATCH: Verb = TEXT("PATCH"); break;
        case EVeilMailHttpMethod::DELETE_Method: Verb = TEXT("DELETE"); break;
    }

    auto HttpRequest = FHttpModule::Get().CreateRequest();
    HttpRequest->SetURL(FString::Printf(TEXT("%s/v1%s"), *BaseUrl, *Path));
    HttpRequest->SetVerb(Verb);
    HttpRequest->SetHeader(TEXT("Authorization"), FString::Printf(TEXT("Bearer %s"), *ApiKey));
    HttpRequest->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
    HttpRequest->SetHeader(TEXT("Accept"), TEXT("application/json"));
    HttpRequest->SetHeader(TEXT("User-Agent"), TEXT("veilmail-unreal/0.1.0"));
    HttpRequest->SetTimeout(TimeoutSeconds);

    if (!Body.IsEmpty())
    {
        HttpRequest->SetContentAsString(Body);
    }

    HttpRequest->OnProcessRequestComplete().BindLambda(
        [OnComplete](FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully)
        {
            if (!bConnectedSuccessfully || !Response.IsValid())
            {
                FVeilMailResponse Result;
                Result.bSuccess = false;
                Result.ErrorMessage = TEXT("Connection failed");
                OnComplete(Result);
                return;
            }

            auto Result = ParseResponse(Response->GetResponseCode(), Response->GetContentAsString());
            OnComplete(Result);
        });

    HttpRequest->ProcessRequest();
}

void FVeilMailHttpClient::Get(const FString& Path, TFunction<void(FVeilMailResponse)> OnComplete)
{
    Request(EVeilMailHttpMethod::GET, Path, TEXT(""), OnComplete);
}

void FVeilMailHttpClient::Post(const FString& Path, TSharedPtr<FJsonObject> Data, TFunction<void(FVeilMailResponse)> OnComplete)
{
    Request(EVeilMailHttpMethod::POST, Path, JsonObjectToString(Data), OnComplete);
}

void FVeilMailHttpClient::Put(const FString& Path, TSharedPtr<FJsonObject> Data, TFunction<void(FVeilMailResponse)> OnComplete)
{
    Request(EVeilMailHttpMethod::PUT, Path, JsonObjectToString(Data), OnComplete);
}

void FVeilMailHttpClient::Patch(const FString& Path, TSharedPtr<FJsonObject> Data, TFunction<void(FVeilMailResponse)> OnComplete)
{
    Request(EVeilMailHttpMethod::PATCH, Path, JsonObjectToString(Data), OnComplete);
}

void FVeilMailHttpClient::Delete(const FString& Path, TFunction<void(FVeilMailResponse)> OnComplete)
{
    Request(EVeilMailHttpMethod::DELETE_Method, Path, TEXT(""), OnComplete);
}

FString FVeilMailHttpClient::JsonObjectToString(TSharedPtr<FJsonObject> JsonObject)
{
    if (!JsonObject.IsValid()) return TEXT("{}");
    FString Output;
    auto Writer = TJsonWriterFactory<>::Create(&Output);
    FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);
    return Output;
}

FVeilMailResponse FVeilMailHttpClient::ParseResponse(int32 StatusCode, const FString& Body)
{
    FVeilMailResponse Result;
    Result.StatusCode = StatusCode;
    Result.Body = Body;
    Result.bSuccess = StatusCode >= 200 && StatusCode < 300;

    TSharedPtr<FJsonObject> JsonObject;
    auto Reader = TJsonReaderFactory<>::Create(Body);
    if (FJsonSerializer::Deserialize(Reader, JsonObject))
    {
        Result.JsonObject = JsonObject;

        if (!Result.bSuccess)
        {
            const TSharedPtr<FJsonObject>* ErrorObject;
            if (JsonObject->TryGetObjectField(TEXT("error"), ErrorObject))
            {
                (*ErrorObject)->TryGetStringField(TEXT("message"), Result.ErrorMessage);
                (*ErrorObject)->TryGetStringField(TEXT("code"), Result.ErrorCode);
            }
        }
    }

    return Result;
}
