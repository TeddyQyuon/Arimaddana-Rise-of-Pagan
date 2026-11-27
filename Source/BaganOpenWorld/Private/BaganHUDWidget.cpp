#include "BaganHUDWidget.h"
#include "BaganCharacter.h"
#include "BaganInteractable.h"
#include "BaganRiddenPawn.h"
#include "BaganVitalsComponent.h"
#include "DayNightManager.h"
#include "ProtagonistSubsystem.h"
#include "WantedLevelComponent.h"
#include "Blueprint/WidgetTree.h"
#include "Components/TextBlock.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"

ABaganCharacter* UBaganHUDWidget::Hero() const { return ABaganRiddenPawn::ResolveRider(GetOwningPlayerPawn()); }

float UBaganHUDWidget::HealthPercent() const
{
	auto* Player = Hero();
	return Player ? Player->Vitals->CurrentHealth / FMath::Max(1.f, Player->Vitals->MaxHealth) : 0.f;
}

float UBaganHUDWidget::StaminaPercent() const
{
	auto* Player = Hero();
	return Player ? Player->Vitals->CurrentStamina / FMath::Max(1.f, Player->Vitals->MaxStamina) : 0.f;
}

EBaganProtagonistId UBaganHUDWidget::ActiveHero() const
{
	return GetGameInstance()->GetSubsystem<UProtagonistSubsystem>()->ActiveProtagonist;
}

int32 UBaganHUDWidget::AlarmStars() const
{
	auto* Player = Hero();
	return Player ? Player->GetWantedComponent()->GetWantedStars() : 0;
}

bool UBaganHUDWidget::ShowSanctuaryBanner() const { return Hero() && Hero()->IsInSacredZone(); }

FText UBaganHUDWidget::InteractionPrompt() const
{
	auto* Player = Hero();
	if (Player && GetOwningPlayerPawn() == Player)
		if (AActor* Target = Player->InteractionTarget()) return IBaganInteractable::Execute_GetInteractPrompt(Target);
	return FText::GetEmpty();
}

FString UBaganHUDWidget::ClockAndSeason() const
{
	TActorIterator<ADayNightManager> Clock(GetWorld());
	if (!Clock) return FString();
	const int32 Minutes = FMath::FloorToInt(Clock->GetTimeOfDay()*60.f);
	const TCHAR* Season = Clock->CurrentSeason == EBaganSeason::Monsoon ? TEXT("Monsoon") :
		Clock->CurrentSeason == EBaganSeason::Hot ? TEXT("Hot") : TEXT("Cool dry");
	return FString::Printf(TEXT("%02d:%02d  %s"), Minutes/60, Minutes%60, Season);
}

TSharedRef<SWidget> UBaganHUDWidget::RebuildWidget()
{
	if (!WidgetTree->RootWidget)
	{
		Summary = WidgetTree->ConstructWidget<UTextBlock>();
		WidgetTree->RootWidget = Summary;
	}
	SetVisibility(ESlateVisibility::HitTestInvisible);
	return Super::RebuildWidget();
}

void UBaganHUDWidget::NativeTick(const FGeometry& Geometry, float Delta)
{
	Super::NativeTick(Geometry, Delta);
	SinceRefresh += Delta;
	if (SinceRefresh < .15f) return;
	SinceRefresh = 0.f;
	if (Summary)
	{
		const TCHAR* Name = ActiveHero() == EBaganProtagonistId::NgaPyi ? TEXT("Nga Pyi") : TEXT("Mi Thaw");
		const FString Text = FString::Printf(TEXT("%s   Health %.0f   Stamina %.0f   Royal Alarm %d\n%s   %s\n%s"), Name,
			100.f*HealthPercent(), 100.f*StaminaPercent(), AlarmStars(), *ClockAndSeason(),
			ShowSanctuaryBanner() ? TEXT("Sanctuary") : TEXT(""), *InteractionPrompt().ToString());
		Summary->SetText(FText::FromString(Text));
	}
	OnHUDUpdated();
}
