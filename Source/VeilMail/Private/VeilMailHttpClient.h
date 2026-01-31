#pragma once

#include "CoreMinimal.h"
#include "VeilMailTypes.h"

class FVeilMailHttpClient
{
public:
    FVeilMailHttpClient(const FString& ApiKey, const FString& BaseUrl, int32 TimeoutSeconds);

    void Request(EVeilMailHttpMethod Method, const FString& Path, const FString& Body, TFunction<void(FVeilMailResponse)> OnComplete);

    void Get(const FString& Path, TFunction<void(FVeilMailResponse)> OnComplete);
    void Post(const FString& Path, TSharedPtr<FJsonObject> Data, TFunction<void(FVeilMailResponse)> OnComplete);
    void Put(const FString& Path, TSharedPtr<FJsonObject> Data, TFunction<void(FVeilMailResponse)> OnComplete);
    void Patch(const FString& Path, TSharedPtr<FJsonObject> Data, TFunction<void(FVeilMailResponse)> OnComplete);
    void Delete(const FString& Path, TFunction<void(FVeilMailResponse)> OnComplete);

private:
    FString ApiKey;
    FString BaseUrl;
    int32 TimeoutSeconds;

    static FString JsonObjectToString(TSharedPtr<FJsonObject> JsonObject);
    static FVeilMailResponse ParseResponse(int32 StatusCode, const FString& Body);
};
