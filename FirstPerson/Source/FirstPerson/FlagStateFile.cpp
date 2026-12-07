#include "FlagStateFile.h"
#include "Misc/FileHelper.h"

namespace
{
	const TCHAR* const HeaderRow = TEXT("FlagId,State");
}

bool FFlagStateFile::Save(const FString& FilePath, const TMap<FName, bool>& Flags)
{
	TArray<FString> Rows;
	Rows.Reserve(Flags.Num() + 1);
	Rows.Add(HeaderRow);

	for (const TPair<FName, bool>& Flag : Flags)
	{
		Rows.Add(FString::Printf(TEXT("%s,%d"), *Flag.Key.ToString(), Flag.Value ? 1 : 0));
	}

	return FFileHelper::SaveStringArrayToFile(Rows, *FilePath);
}

bool FFlagStateFile::Load(const FString& FilePath, TMap<FName, bool>& OutFlags)
{
	TArray<FString> Rows;
	if (!FFileHelper::LoadFileToStringArray(Rows, *FilePath))
	{
		return false;
	}

	for (const FString& Row : Rows)
	{
		FString Id;
		FString State;
		if (!Row.Split(TEXT(","), &Id, &State))
		{
			continue;
		}

		Id.TrimStartAndEndInline();
		State.TrimStartAndEndInline();
		if (Id.IsEmpty() || Id == TEXT("FlagId") || (State != TEXT("0") && State != TEXT("1")))
		{
			continue;
		}

		OutFlags.Add(FName(*Id), State == TEXT("1"));
	}

	return true;
}
