#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "VeilMailTypes.h"
#include "VeilMailClient.generated.h"

class FVeilMailHttpClient;
class UVeilMailEmails;
class UVeilMailDomains;
class UVeilMailTemplates;
class UVeilMailAudiences;
class UVeilMailCampaigns;
class UVeilMailWebhooksResource;
class UVeilMailTopics;
class UVeilMailProperties;
class UVeilMailSequences;
class UVeilMailFeeds;
class UVeilMailForms;
class UVeilMailAnalytics;

UCLASS(BlueprintType)
class VEILMAIL_API UVeilMailClient : public UObject
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "VeilMail", meta = (DisplayName = "Create VeilMail Client"))
    static UVeilMailClient* CreateClient(const FString& ApiKey, const FString& BaseUrl = TEXT("https://api.veilmail.xyz"));

    UFUNCTION(BlueprintCallable, Category = "VeilMail", meta = (DisplayName = "Create VeilMail Client From Settings"))
    static UVeilMailClient* CreateFromSettings();

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Emails")
    void SendEmail(const FString& From, const FString& To, const FString& Subject, const FString& Html, FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Emails")
    void GetEmail(const FString& EmailId, FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Emails")
    void ListEmails(FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Templates")
    void ListTemplates(FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Templates")
    void GetTemplate(const FString& TemplateId, FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Domains")
    void ListDomains(FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Audiences")
    void ListAudiences(FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Campaigns")
    void ListCampaigns(FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Campaigns")
    void SendCampaign(const FString& CampaignId, FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Webhooks")
    void ListWebhooks(FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail|Analytics")
    void GetAnalyticsOverview(FOnVeilMailResponse OnComplete);

    UFUNCTION(BlueprintCallable, Category = "VeilMail")
    void RawRequest(EVeilMailHttpMethod Method, const FString& Path, const FString& JsonBody, FOnVeilMailResponse OnComplete);

private:
    void Initialize(const FString& ApiKey, const FString& BaseUrl, int32 TimeoutSeconds);

    TSharedPtr<FVeilMailHttpClient> HttpClient;
};
