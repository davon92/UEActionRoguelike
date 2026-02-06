// Fill out your copyright notice in the Description page of Project Settings.


#include "RogueProjectileBlackHole.h"

#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PhysicsEngine/RadialForceComponent.h"




// Sets default values
ARogueProjectileBlackHole::ARogueProjectileBlackHole()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SphereComponent->SetCollisionProfileName("OverlapAll");
	LoopedNiagraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("LoopedNiagaraComp"));
	LoopedNiagraComponent->SetupAttachment(SphereComponent);
	LoopedAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("LoopedAudioComp"));
	LoopedAudioComponent->SetupAttachment(SphereComponent);
	RadialForceComponent = CreateDefaultSubobject<URadialForceComponent>(TEXT("RadialForceComp"));
	RadialForceComponent->SetupAttachment(SphereComponent);
	RadialForceComponent->ImpulseStrength = -1000.0;
	RadialForceComponent->ForceStrength = 100.0;
	RadialForceComponent->Radius = 600;
	RadialForceComponent->bImpulseVelChange = true;
	RadialForceComponent->AddCollisionChannelToAffect(ECC_PhysicsBody);
}

void ARogueProjectileBlackHole::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	SphereComponent->OnComponentBeginOverlap.AddDynamic(this,&ARogueProjectileBlackHole::OnComponentBeginOverlap);
	SphereComponent->IgnoreActorWhenMoving(GetInstigator(),true);
}

void ARogueProjectileBlackHole::BeginPlay()
{
	Super::BeginPlay();
	
	FTimerHandle ExplosionDelayTimerHandle;
	GetWorldTimerManager().SetTimer(ExplosionDelayTimerHandle, this, &ARogueProjectileBlackHole::GravityWellTimerElapsed,ActiveTime);
}

void ARogueProjectileBlackHole::OnComponentBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult)
{
	if (OtherComp->IsSimulatingPhysics())
	{
		OtherActor->Destroy();
	}
}

void ARogueProjectileBlackHole::GravityWellTimerElapsed()
{
	Destroy();
}

void ARogueProjectileBlackHole::Tick(float DeltaTime)
{
	RadialForceComponent->FireImpulse();
	Super::Tick(DeltaTime);
}



