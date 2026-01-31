#include "VeilMailClient.h"
#include "VeilMailHttpClient.h"
#include "VeilMailSettings.h"
#include "Serialization/JsonSerializer.h"

UVeilMailClient* UVeilMailClient::CreateClient(const FString& ApiKey, const FString& BaseUrl)
{
    auto* Client = NewObject<UVeilMailClient>();
    Client->Initialize(ApiKey, BaseUrl, 30);
    return Client;
}

UVeilMailClient* UVeilMailClient::CreateFromSettings()
{
    const auto* Settings = UVeilMailSettings::Get();
    auto* Client = NewObject<UVeilMailClient>();
    Client->Initialize(Settings->ApiKey, Settings->BaseUrl, Settings->TimeoutSeconds);
    return Client;
}

void UVeilMailClient::Initialize(const FString& ApiKey, const FString& BaseUrl, int32 TimeoutSeconds)
{
    HttpClient = MakeShared<FVeilMailHttpClient>(ApiKey, BaseUrl, TimeoutSeconds);
}

void UVeilMailClient::SendEmail(const FString& From, const FString& To, const FString& Subject, const FString& Html, FOnVeilMailResponse OnComplete)
{
    auto Data = MakeShared<FJsonObject>();
    Data->SetStringField(TEXT("from"), From);
    Data->SetStringField(TEXT("to"), To);
    Data->SetStringField(TEXT("subject"), Subject);
    Data->SetStringField(TEXT("html"), Html);

    HttpClient->Post(TEXT("/emails"), Data, [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::GetEmail(const FString& EmailId, FOnVeilMailResponse OnComplete)
{
    HttpClient->Get(FString::Printf(TEXT("/emails/%s"), *EmailId), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::ListEmails(FOnVeilMailResponse OnComplete)
{
    HttpClient->Get(TEXT("/emails"), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::ListTemplates(FOnVeilMailResponse OnComplete)
{
    HttpClient->Get(TEXT("/templates"), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::GetTemplate(const FString& TemplateId, FOnVeilMailResponse OnComplete)
{
    HttpClient->Get(FString::Printf(TEXT("/templates/%s"), *TemplateId), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::ListDomains(FOnVeilMailResponse OnComplete)
{
    HttpClient->Get(TEXT("/domains"), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::ListAudiences(FOnVeilMailResponse OnComplete)
{
    HttpClient->Get(TEXT("/audiences"), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::ListCampaigns(FOnVeilMailResponse OnComplete)
{
    HttpClient->Get(TEXT("/campaigns"), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::SendCampaign(const FString& CampaignId, FOnVeilMailResponse OnComplete)
{
    HttpClient->Post(FString::Printf(TEXT("/campaigns/%s/send"), *CampaignId), MakeShared<FJsonObject>(), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::ListWebhooks(FOnVeilMailResponse OnComplete)
{
    HttpClient->Get(TEXT("/webhooks"), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::GetAnalyticsOverview(FOnVeilMailResponse OnComplete)
{
    HttpClient->Get(TEXT("/analytics/overview"), [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}

void UVeilMailClient::RawRequest(EVeilMailHttpMethod Method, const FString& Path, const FString& JsonBody, FOnVeilMailResponse OnComplete)
{
    HttpClient->Request(Method, Path, JsonBody, [OnComplete](FVeilMailResponse Response)
    {
        OnComplete.ExecuteIfBound(Response.bSuccess, Response);
    });
}
