// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/Framework/InstanceCombatManager.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"


// Sets default values
AInstanceCombatManager::AInstanceCombatManager()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void AInstanceCombatManager::BeginPlay()
{
	Super::BeginPlay();
	SetupInputComponent();
}

void AInstanceCombatManager::SetupInputComponent()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC) return;
	EnableInput(PC);
	
	if (InputComponent)
	{
		InputComponent -> BindKey(EKeys::One, IE_Pressed, this, &AInstanceCombatManager::OnOneKeyPressed);
	}
}

void AInstanceCombatManager::OnOneKeyPressed()
{
	if (!CharacterClassToSpawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("AInstanceCombatManager: CharacterClassToSpawn is NULL"));
		return;
	}
	
	ACharacter* PlayerCharacter = Cast<ACharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (!PlayerCharacter) return;
	
	FVector SpawnLocation = PlayerCharacter->GetActorLocation();
	FRotator SpawnRotation = PlayerCharacter->GetActorRotation();
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	SpawnParams.Owner = this;
	
	ACharacter* NewEnemy = GetWorld() -> SpawnActor<ACharacter>(CharacterClassToSpawn, SpawnLocation, SpawnRotation, SpawnParams);
	
	if (NewEnemy)
	{
		ActiveEnemies.Add(NewEnemy);
		UE_LOG(LogTemp, Warning, TEXT("AInstanceCombatManager: New Enemy Spawn. Total Tracked: %d"), ActiveEnemies.Num());
		
		//Bind to Damage Events to monitor health changes
		NewEnemy->OnTakeAnyDamage.AddDynamic(this, &AInstanceCombatManager::OnEnemyDamaged);
		
		//Bind to Destruction event to clean up TArray when they die
		NewEnemy->OnDestroyed.AddDynamic(this, &AInstanceCombatManager::OnEnemyDestoryed);
	}
}

void AInstanceCombatManager::OnEnemyDamaged(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (!DamagedActor) return;
	//AMyEnemy Enemy = Cast<AMyEnemy>(DamagedActor)
	//Enemy->GetHealth();, etc...
	
	UE_LOG(LogTemp, Log, TEXT("AInstanceCombatManager: Track Enemy %s took %f damage:"), *DamageCauser->GetName(), Damage);
}

void AInstanceCombatManager::OnEnemyDestoryed(AActor* DestroyedActor)
{
	ACharacter* DefeatedEnemy = Cast<ACharacter>(DestroyedActor);
	if (DefeatedEnemy && ActiveEnemies.Contains(DefeatedEnemy))
	{
		ActiveEnemies.Remove(DefeatedEnemy);
		
		UE_LOG(LogTemp, Log, TEXT("AInstanceCombatManager: Tracked Enemy destoryed! Remaining: %d"), ActiveEnemies.Num());
		
		if (ActiveEnemies.Num() == 0)
		{
			UE_LOG(LogTemp, Log, TEXT("AInstanceCombatManager: All enemies defeated!"));

		}
	}
}

// Called every frame
void AInstanceCombatManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

