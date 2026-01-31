#include "VeilMailSettings.h"

UVeilMailSettings::UVeilMailSettings()
    : BaseUrl(TEXT("https://api.veilmail.xyz"))
    , TimeoutSeconds(30)
    , bStripKeyInShipping(true)
{
}

const UVeilMailSettings* UVeilMailSettings::Get()
{
    return GetDefault<UVeilMailSettings>();
}
