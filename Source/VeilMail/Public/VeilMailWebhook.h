#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VeilMailWebhook.generated.h"

UCLASS()
class VEILMAIL_API UVeilMailWebhook : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "VeilMail|Webhook")
    static bool VerifySignature(const FString& Payload, const FString& Signature, const FString& Secret);
};
