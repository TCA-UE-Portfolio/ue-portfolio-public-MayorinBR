#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ProgressFlagSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnProgressFlagChanged, FName, FlagId, bool, bValue);

/// <summary>
/// Holds the progress flags of the game, such as opened doors and switched levers.
/// Lives in the game instance so the flags survive level loads, and mirrors them to flag_state.csv
/// in the project root so they also survive between play sessions.
/// </summary>
UCLASS()
class FIRSTPERSON_API UProgressFlagSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/// <summary>
	/// Loads the flag states stored in flag_state.csv, if the file exists.
	/// </summary>
	/// <param name="Collection">Subsystem collection that owns this subsystem.</param>
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/// <summary>
	/// Sets a flag, writes the file when the flag is new or changed, and notifies listeners only when its value changes.
	/// </summary>
	/// <param name="FlagId">Unique identifier of the flag.</param>
	/// <param name="bValue">New value of the flag.</param>
	UFUNCTION(BlueprintCallable, Category = "Progress")
	void SetFlag(FName FlagId, bool bValue);

	/// <summary>
	/// Reads a flag.
	/// </summary>
	/// <param name="FlagId">Unique identifier of the flag.</param>
	/// <returns>True when the flag is set, false when it is off or was never set.</returns>
	UFUNCTION(BlueprintPure, Category = "Progress")
	bool GetFlag(FName FlagId) const;

	/// <summary>
	/// Checks that every given flag is set.
	/// </summary>
	/// <param name="FlagIds">Flags that must all be set.</param>
	/// <returns>True when all flags are set, or when the list is empty.</returns>
	UFUNCTION(BlueprintPure, Category = "Progress")
	bool AreAllFlagsSet(const TArray<FName>& FlagIds) const;

	/// <summary>
	/// Broadcast whenever a flag changes value.
	/// </summary>
	UPROPERTY(BlueprintAssignable, Category = "Progress")
	FOnProgressFlagChanged OnFlagChanged;

private:
	/// <summary>
	/// Builds the absolute path of flag_state.csv in the project root.
	/// </summary>
	/// <returns>Absolute path of the flag state file.</returns>
	static FString GetFilePath();

	TMap<FName, bool> Flags;
};
