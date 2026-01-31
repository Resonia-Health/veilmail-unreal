#pragma once

#include "CoreMinimal.h"
#include "VeilMailTypes.generated.h"

USTRUCT(BlueprintType)
struct VEILMAIL_API FVeilMailResponse
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "VeilMail")
    bool bSuccess = false;

    UPROPERTY(BlueprintReadOnly, Category = "VeilMail")
    int32 StatusCode = 0;

    UPROPERTY(BlueprintReadOnly, Category = "VeilMail")
    FString Body;

    UPROPERTY(BlueprintReadOnly, Category = "VeilMail")
    FString ErrorMessage;

    UPROPERTY(BlueprintReadOnly, Category = "VeilMail")
    FString ErrorCode;

    TSharedPtr<FJsonObject> JsonObject;
};

DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnVeilMailResponse, bool, bSuccess, const FVeilMailResponse&, Response);

UENUM(BlueprintType)
enum class EVeilMailHttpMethod : uint8
{
    GET,
    POST,
    PUT,
    PATCH,
    DELETE_Method UMETA(DisplayName = "DELETE")
};
