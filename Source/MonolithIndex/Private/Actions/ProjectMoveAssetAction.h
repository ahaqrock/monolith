#pragma once

#include "CoreMinimal.h"
#include "MonolithToolRegistry.h"

class FProjectMoveAssetAction
{
public:
	static FMonolithActionResult Execute(const TSharedPtr<FJsonObject>& Params);
	static FString GetName() { return TEXT("move_asset"); }
	static FString GetDescription() { return TEXT("Move/rename an asset to a new path, creating a redirector at the old location"); }
	static TSharedPtr<FJsonObject> GetSchema();
};
