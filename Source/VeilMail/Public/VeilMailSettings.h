#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "VeilMailSettings.generated.h"

UCLASS(config = VeilMail, defaultconfig, meta = (DisplayName = "VeilMail"))
class VEILMAIL_API UVeilMailSettings : public UDeveloperSettings
{
    GENERATED_BODY()

public:
    UVeilMailSettings();

    UPROPERTY(config, EditAnywhere, Category = "Authentication", meta = (DisplayName = "API Key"))
    FString ApiKey;

    UPROPERTY(config, EditAnywhere, Category = "Connection", meta = (DisplayName = "Base URL"))
    FString BaseUrl;

    UPROPERTY(config, EditAnywhere, Category = "Connection", meta = (DisplayName = "Timeout (seconds)", ClampMin = "5", ClampMax = "120"))
    int32 TimeoutSeconds;

    UPROPERTY(config, EditAnywhere, Category = "Security", meta = (DisplayName = "Strip API Key in Shipping Builds"))
    bool bStripKeyInShipping;

    virtual FName GetCategoryName() const override { return FName(TEXT("Plugins")); }
    virtual FName GetSectionName() const override { return FName(TEXT("VeilMail")); }

    static const UVeilMailSettings* Get();
};
