#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaganInteractable.h"
#include "BaganActivitySite.generated.h"

UENUM(BlueprintType)
enum class EBaganSiteUse : uint8
{
	OfferMission,
	CompleteObjective,
	BuyGoods,
	SellGoods,
	UseRemedy,
	EquipGear,
	ChangeDisguise,
	ReadCipher,
	SaveRest,
	LoadRest
};
UCLASS()
class BAGANOPENWORLD_API ABaganActivitySite : public AActor, public IBaganInteractable
{
	GENERATED_BODY()
public:
	ABaganActivitySite();
	virtual void Interact_Implementation(AActor* InstigatorActor) override;
	virtual FText GetInteractPrompt_Implementation() const override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class UBoxComponent> InteractionBounds;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	EBaganSiteUse SiteUse = EBaganSiteUse::OfferMission;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	FName RecordId;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	int32 Quantity = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	FText Prompt;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	FString SaveSlot = TEXT("BaganRest");
	UFUNCTION(BlueprintImplementableEvent, Category="Bagan")
	void OnSiteResult(bool bSuccess);
};
