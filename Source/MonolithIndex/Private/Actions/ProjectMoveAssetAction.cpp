#include "Actions/ProjectMoveAssetAction.h"
#include "MonolithParamSchema.h"
#include "EditorAssetLibrary.h"
#include "Editor.h"

FMonolithActionResult FProjectMoveAssetAction::Execute(const TSharedPtr<FJsonObject>& Params)
{
	const FString AssetPath = Params->GetStringField(TEXT("asset_path"));
	if (AssetPath.IsEmpty())
	{
		return FMonolithActionResult::Error(TEXT("'asset_path' parameter is required"), -32602);
	}

	const FString DestPath = Params->GetStringField(TEXT("dest_path"));
	if (DestPath.IsEmpty())
	{
		return FMonolithActionResult::Error(TEXT("'dest_path' parameter is required"), -32602);
	}

	if (!UEditorAssetLibrary::DoesAssetExist(AssetPath))
	{
		return FMonolithActionResult::Error(FString::Printf(TEXT("Source asset not found: %s"), *AssetPath));
	}

	if (UEditorAssetLibrary::DoesAssetExist(DestPath))
	{
		return FMonolithActionResult::Error(FString::Printf(TEXT("Destination already exists: %s"), *DestPath));
	}

	const bool bSuccess = UEditorAssetLibrary::RenameAsset(AssetPath, DestPath);
	if (!bSuccess)
	{
		return FMonolithActionResult::Error(FString::Printf(TEXT("Failed to move asset from '%s' to '%s'"), *AssetPath, *DestPath));
	}

	auto Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetStringField(TEXT("source"), AssetPath);
	Result->SetStringField(TEXT("destination"), DestPath);
	Result->SetStringField(TEXT("message"), FString::Printf(TEXT("Moved '%s' -> '%s' (redirector created at source)"), *AssetPath, *DestPath));
	return FMonolithActionResult::Success(Result);
}

TSharedPtr<FJsonObject> FProjectMoveAssetAction::GetSchema()
{
	return FParamSchemaBuilder()
		.Required(TEXT("asset_path"), TEXT("string"), TEXT("Current package path of the asset (e.g. /Game/SC/Temp/POM/Master/MM_InteriorMapping)"))
		.Required(TEXT("dest_path"), TEXT("string"), TEXT("Destination package path (e.g. /Game/SC/Resources/Materials/MM_InteriorMapping)"))
		.Build();
}
