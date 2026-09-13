// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InstanceCombatManager.generated.h"

UCLASS()
class AJRPG_PROTOTYPE_API AInstanceCombatManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AInstanceCombatManager();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat | Debug | Spawning")
	TSubclassOf<ACharacter> CharacterClassToSpawn;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat | Debug | Tracking")
	TArray<AActor*> ActiveEnemies;

	void OnOneKeyPressed();
	
	UFUNCTION()
	void OnEnemyDamaged(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);
	
	UFUNCTION()
	void OnEnemyDestoryed(AActor* DestroyedActor);
	
private:	
	void SetupInputComponent();
};
