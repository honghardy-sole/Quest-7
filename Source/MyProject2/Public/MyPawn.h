#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h" // [기능] FInputActionValue 사용을 위한 필수 헤더
#include "MyPawn.generated.h"

class UCapsuleComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;

UCLASS()
class MYPROJECT2_API AMyPawn : public APawn
{
    GENERATED_BODY()

public:
    AMyPawn();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Pawn|Collision")
    UCapsuleComponent* CapsuleComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Pawn|Mesh")
    USkeletalMeshComponent* SkeletalMeshComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Pawn|Camera")
    USpringArmComponent* SpringArmComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Pawn|Camera")
    UCameraComponent* CameraComp;

    // --- 입력 에셋 ---
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pawn|Input")
    UInputMappingContext* DefaultMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pawn|Input")
    UInputAction* MoveAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pawn|Input")
    UInputAction* LookAction;

    // --- 스탯 ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Stat")
    float MoveSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Stat")
    float RotationSensitivity;

    virtual void BeginPlay() override;

    /* [기능] 입력 데이터를 받아 실시간으로 이동/회전 처리 */
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);

public:
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};