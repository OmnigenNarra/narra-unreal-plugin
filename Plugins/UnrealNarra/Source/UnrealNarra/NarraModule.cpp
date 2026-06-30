#include "NarraModule.h"
#include "NarraPCH.h"
#include "Runtime/Narra.h"

#define LOCTEXT_NAMESPACE "NarraPluginRuntimeModule"

IMPLEMENT_MODULE(FNarraModule, UnrealNarra)
DEFINE_LOG_CATEGORY(LogNarra);

void FNarraModule::StartupModule()
{

}

void FNarraModule::ShutdownModule()
{
    FNarra::DestroyInstance();
}

#undef LOCTEXT_NAMESPACE
