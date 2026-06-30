#pragma once

namespace Narra
{
#define DEFINE_NARRA_VERSION(Name, \
    iAssetMajor, iAssetMinor, iAssetPatch, \
    iStoryMajor, iStoryMinor, iStoryPatch, \
    iJsonMajor, iJsonMinor, iJsonPatch) \
    template<> \
    struct VersionTraits<EVersion::##Name> \
    { \
        const static int32 AssetMajor = iAssetMajor; \
        const static int32 AssetMinor = iAssetMinor; \
        const static int32 AssetPatch = iAssetPatch; \
        \
        const static int32 StoryMajor = iStoryMajor; \
        const static int32 StoryMinor = iStoryMinor; \
        const static int32 StoryPatch = iStoryPatch; \
        \
        const static int32 JsonMajor = iJsonMajor; \
        const static int32 JsonMinor = iJsonMinor; \
        const static int32 JsonPatch = iJsonPatch; \
    };

    /////////////////////////////////////////////////////////////////////////////
    // Versions
    /////////////////////////////////////////////////////////////////////////////
    enum class EVersion : int32
    {
        Base,
        Last
    };

    const EVersion CurrentVersion = static_cast<EVersion>(static_cast<int32>(EVersion::Last) - 1);

    template<EVersion>
    struct VersionTraits
    {
    };

    //////////////////////////////////////////////////////////////////////////////
    // Definitions
    //////////////////////////////////////////////////////////////////////////////
    DEFINE_NARRA_VERSION(Base, /**/ 1, 0, 0, /**/ 4, 11, 0, /**/ 4, 3, 0);

#undef DEFINE_NARRA_VERSION
}