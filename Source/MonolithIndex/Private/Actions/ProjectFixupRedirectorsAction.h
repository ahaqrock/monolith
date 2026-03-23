#pragma once

#include "CoreMinimal.h"
#include "MonolithToolRegistry.h"

class FProjectFixupRedirectorsAction
{
public:
	static FMonolithActionResult Execute(const TSharedPtr<FJsonObject>& Params);
	static FString GetName() { return TEXT("fixup_redirectors"); }
	static FString GetDescription() { return TEXT("Fix up redirectors in a folder — updates all references to point to new locations and removes redirector assets"); }
	static TSharedPtr<FJsonObject> GetSchema();
};
