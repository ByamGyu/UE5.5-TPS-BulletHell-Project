#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "NiagaraComponent.h"
#include "STR_BulletDamageDecreasePerDistanceInfo.h"
#include "STR_BulletInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_BulletInfo : public FTableRowBase
{
	GENERATED_BODY()


public:
	// PS_BulletBody와 동시에 존재해서는 안됨!
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* Bullet_SM;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* Bullet_Material;
	
	// Bullet_SM과 동시에 존재해서는 안됨!
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystem* PS_BulletBody;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor Bullet_BodyColor = FLinearColor(-1.0f, -1.0f, -1.0f, -1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UNiagaraSystem* NS_BulletTrail;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor Bullet_TrailColor = FLinearColor(-1.0f, -1.0f, -1.0f, -1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Trail_LifeTime = -1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Trail_RibbonWidth = -1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CollisionRadius = -1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName CollisionName = FName("NoCollision");

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Bullet_Speed = -1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Bullet_LifeTime = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Bullet_Damage = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_BulletDamageDecreasePerDistanceInfo BulletDamageDecreaseInfo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CanDodge = true;
};