#pragma once

#include "CoreMinimal.h"

/// <summary>
/// Reads and writes flag states as a CSV file with one "FlagId,State" row per flag, where State is 0 or 1.
/// </summary>
struct FIRSTPERSON_API FFlagStateFile
{
	/// <summary>
	/// Writes every flag and its state to the given file, replacing its previous content.
	/// </summary>
	/// <param name="FilePath">Absolute path of the CSV file.</param>
	/// <param name="Flags">Flag states to write.</param>
	/// <returns>True when the file was written.</returns>
	static bool Save(const FString& FilePath, const TMap<FName, bool>& Flags);

	/// <summary>
	/// Reads the flag states from the given file. Rows that cannot be parsed are skipped.
	/// </summary>
	/// <param name="FilePath">Absolute path of the CSV file.</param>
	/// <param name="OutFlags">Receives the flag states read from the file.</param>
	/// <returns>True when the file exists and could be read.</returns>
	static bool Load(const FString& FilePath, TMap<FName, bool>& OutFlags);
};
