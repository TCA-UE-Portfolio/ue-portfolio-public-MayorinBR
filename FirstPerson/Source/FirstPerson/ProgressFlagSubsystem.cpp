#include "ProgressFlagSubsystem.h"
#include "FlagStateFile.h"
#include "Misc/Paths.h"

DEFINE_LOG_CATEGORY_STATIC(LogProgressFlags, Log, All);

void UProgressFlagSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	FFlagStateFile::Load(GetFilePath(), Flags);
}

void UProgressFlagSubsystem::SetFlag(FName FlagId, bool bValue)
{
	if (FlagId.IsNone())
	{
		return;
	}

	const bool* Existing = Flags.Find(FlagId);
	const bool bIsNew = Existing == nullptr;
	const bool bChanged = bValue != GetFlag(FlagId);

	if (!bIsNew && !bChanged)
	{
		return;
	}

	Flags.Add(FlagId, bValue);
	FFlagStateFile::Save(GetFilePath(), Flags);
	UE_LOG(LogProgressFlags, Log, TEXT("Flag %s = %d"), *FlagId.ToString(), bValue ? 1 : 0);

	if (bChanged)
	{
		OnFlagChanged.Broadcast(FlagId, bValue);
	}
}

bool UProgressFlagSubsystem::GetFlag(FName FlagId) const
{
	const bool* Value = Flags.Find(FlagId);
	return Value && *Value;
}

bool UProgressFlagSubsystem::AreAllFlagsSet(const TArray<FName>& FlagIds) const
{
	for (const FName& FlagId : FlagIds)
	{
		if (!GetFlag(FlagId))
		{
			return false;
		}
	}

	return true;
}

FString UProgressFlagSubsystem::GetFilePath()
{
	return FPaths::ConvertRelativePathToFull(FPaths::ProjectDir(), TEXT("flag_state.csv"));
}
