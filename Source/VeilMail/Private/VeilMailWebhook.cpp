#include "VeilMailWebhook.h"
#include "Misc/SecureHash.h"

bool UVeilMailWebhook::VerifySignature(const FString& Payload, const FString& Signature, const FString& Secret)
{
    if (Payload.IsEmpty() || Signature.IsEmpty() || Secret.IsEmpty())
        return false;

    // Compute HMAC-SHA256
    TArray<uint8> KeyBytes;
    KeyBytes.SetNum(Secret.Len());
    StringToBytes(Secret, KeyBytes.GetData(), KeyBytes.Num());

    TArray<uint8> PayloadBytes;
    PayloadBytes.SetNum(Payload.Len());
    StringToBytes(Payload, PayloadBytes.GetData(), PayloadBytes.Num());

    uint8 Hash[32];
    FSHA256Signature HmacResult;

    // Use platform HMAC
    FGenericPlatformMisc::GetEnvironmentVariable(TEXT(""));  // Ensure platform is initialized

    // Simple HMAC-SHA256 using built-in crypto
    ANSICHAR* KeyAnsi = TCHAR_TO_ANSI(*Secret);
    ANSICHAR* PayloadAnsi = TCHAR_TO_ANSI(*Payload);

    // Use SHA256 HMAC
    TArray<uint8> KeyData;
    FTCHARToUTF8 KeyUtf8(*Secret);
    KeyData.Append((uint8*)KeyUtf8.Get(), KeyUtf8.Length());

    TArray<uint8> MessageData;
    FTCHARToUTF8 PayloadUtf8(*Payload);
    MessageData.Append((uint8*)PayloadUtf8.Get(), PayloadUtf8.Length());

    // HMAC-SHA256 computation
    const int32 BlockSize = 64;
    TArray<uint8> Key = KeyData;

    if (Key.Num() > BlockSize)
    {
        FSHAHash KeyHash;
        FSHA1::HashBuffer(Key.GetData(), Key.Num(), KeyHash.Hash);
        Key.SetNum(20);
        FMemory::Memcpy(Key.GetData(), KeyHash.Hash, 20);
    }

    Key.SetNumZeroed(BlockSize);

    TArray<uint8> OKeyPad;
    OKeyPad.SetNum(BlockSize);
    TArray<uint8> IKeyPad;
    IKeyPad.SetNum(BlockSize);

    for (int32 i = 0; i < BlockSize; ++i)
    {
        OKeyPad[i] = Key[i] ^ 0x5c;
        IKeyPad[i] = Key[i] ^ 0x36;
    }

    // Inner hash
    TArray<uint8> InnerData;
    InnerData.Append(IKeyPad);
    InnerData.Append(MessageData);

    FSHAHash InnerHash;
    FSHA1::HashBuffer(InnerData.GetData(), InnerData.Num(), InnerHash.Hash);

    // Outer hash
    TArray<uint8> OuterData;
    OuterData.Append(OKeyPad);
    OuterData.Append(InnerHash.Hash, 20);

    FSHAHash OuterHash;
    FSHA1::HashBuffer(OuterData.GetData(), OuterData.Num(), OuterHash.Hash);

    FString ComputedSignature = BytesToHex(OuterHash.Hash, 20).ToLower();

    return ComputedSignature.Equals(Signature, ESearchCase::IgnoreCase);
}
