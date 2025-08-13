#include "Bullet_Boss.h"

#include "Materials/MaterialInstanceDynamic.h"

#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"

#include "AllCharacterBase.h"



ABullet_Boss::ABullet_Boss()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionComponent->InitSphereRadius(20.0f);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh1"));
	Mesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
	Mesh->SetupAttachment(RootComponent);

	
	BulletName = FName("Bullet_Boss");	
}

void ABullet_Boss::BeginPlay()
{
	Super::BeginPlay();
}

void ABullet_Boss::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABullet_Boss::ChangeMeshColor(FLinearColor _Color)
{
	Super::ChangeMeshColor(_Color);
}

void ABullet_Boss::SetBulletTrailOnOff(bool _Value)
{
	Super::SetBulletTrailOnOff(_Value);
}

void ABullet_Boss::SetBulletTrailColor(FLinearColor _Color)
{
	Super::SetBulletTrailColor(_Color);
}

void ABullet_Boss::SetBulletTrailLifeTime(float _Value)
{
	Super::SetBulletTrailLifeTime(_Value);


	if (NSComponent_Trail == nullptr || NS_BulletTrail == nullptr) return;


	NSComponent_Trail->SetFloatParameter(FName("U_LifeTime"), _Value);
}

void ABullet_Boss::SetBulletTrailRibbonWidth(float _Value)
{
	Super::SetBulletTrailRibbonWidth(_Value);


	if (NSComponent_Trail == nullptr || NS_BulletTrail == nullptr) return;


	NSComponent_Trail->SetFloatParameter(FName("U_RibbonWidth"), _Value);
}
