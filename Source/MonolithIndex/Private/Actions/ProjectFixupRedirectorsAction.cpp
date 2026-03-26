#include "Actions/ProjectFixupRedirectorsAction.h"
#include "MonolithParamSchema.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "IAssetTools.h"
#include "Editor.h"

FMonolithActionResult FProjectFixupRedirectorsAction::Execute(const TSharedPtr<FJsonObject>& Params)
{
	FString FolderPath = Params->GetStringField(TEXT("folder_path"));
	if (FolderPath.IsEmpty())
	{
		FolderPath = TEXT("/Game/");
	}

	// Find all redirectors in the folder
	IAssetRegistry& AssetRegistry = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get();

	FARFilter Filter;
	Filter.PackagePaths.Add(FName(*FolderPath));
	Filter.bRecursivePaths = true;
	Filter.ClassPaths.Add(UObjectRedirector::StaticClass()->GetClassPathName());

	TArray<FAssetData> RedirectorAssets;
	AssetRegistry.GetAssets(Filter, RedirectorAssets);

	if (RedirectorAssets.Num() == 0)
	{
		auto Result = MakeShared<FJsonObject>();
		Result->SetBoolField(TEXT("success"), true);
		Result->SetNumberField(TEXT("redirectors_fixed"), 0);
		Result->SetStringField(TEXT("message"), FString::Printf(TEXT("No redirectors found in '%s'"), *FolderPath));
		return FMonolithActionResult::Success(Result);
	}

	// Load the redirector objects
	TArray<UObjectRedirector*> Redirectors;
	for (const FAssetData& Asset : RedirectorAssets)
	{
		if (UObjectRedirector* Redirector = Cast<UObjectRedirector>(Asset.GetAsset()))
		{
			Redirectors.Add(Redirector);
		}
	}

	// Fix up references and delete redirectors
	IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>(TEXT("AssetTools")).Get();
	AssetTools.FixupReferencers(Redirectors, false, ERedirectFixupMode::DeleteFixedUpRedirectors);

	auto Result = MakeShared<FJsonObject>();
	Result->SetBoolField(TEXT("success"), true);
	Result->SetNumberField(TEXT("redirectors_fixed"), Redirectors.Num());
	Result->SetStringField(TEXT("message"), FString::Printf(TEXT("Fixed %d redirectors in '%s'"), Redirectors.Num(), *FolderPath));
	return FMonolithActionResult::Success(Result);
}

TSharedPtr<FJsonObject> FProjectFixupRedirectorsAction::GetSchema()
{
	return FParamSchemaBuilder()
		.Optional(TEXT("folder_path"), TEXT("string"), TEXT("Folder path to fix redirectors in (default: /Game/)"), TEXT("/Game/"))
		.Build();
}
