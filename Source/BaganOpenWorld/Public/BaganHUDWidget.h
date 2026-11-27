#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BaganTypes.h"
#include "BaganHUDWidget.generated.h"

UCLASS()
class BAGANOPENWORLD_API UBaganHUDWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure, Category="Bagan")
	float HealthPercent() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	float StaminaPercent() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	EBaganProtagonistId ActiveHero() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	int32 AlarmStars() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool ShowSanctuaryBanner() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	FText InteractionPrompt() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	FString ClockAndSeason() const;
	UFUNCTION(BlueprintImplementableEvent, Category="Bagan")
	void OnHUDUpdated();
protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeTick(const FGeometry& Geometry, float Delta) override;
private:
	class ABaganCharacter* Hero() const;
	UPROPERTY(Transient)
	TObjectPtr<class UTextBlock> Summary;
	float SinceRefresh = 1.f;
};
