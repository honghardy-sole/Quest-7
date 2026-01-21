#include "MyPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

AMyPawn::AMyPawn()
{
    PrimaryActorTick.bCanEverTick = true;

    CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
    SetRootComponent(CapsuleComp);

    SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComp"));
    SkeletalMeshComp->SetupAttachment(RootComponent);
    // 메쉬의 앞방향이 캡슐의 정면(X축)을 보게 고정 (이미지 확인 후 -90 또는 0)
    SkeletalMeshComp->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
    SpringArmComp->SetupAttachment(RootComponent);
    SpringArmComp->bUsePawnControlRotation = false;

    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
    CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);

    MoveSpeed = 600.0f;
    RotationSensitivity = 1.0f;
}

// 힌트  BeginPlay
void AMyPawn::BeginPlay()
{
    Super::BeginPlay();

    // 힌트 Controller를 PlayerController로 캐스팅
    if (APlayerController* PC = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultMappingContext, 0);
        }
    }
}

// 힌트 SetupPlayerInputComponent
void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyPawn::Move);
        EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyPawn::Look);
    }
}
void AMyPawn::Move(const FInputActionValue& Value)
{
    FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        // 컨트롤러의 회전값(Yaw)을 기준으로 월드 방향 벡터 추출
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);

        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);



        // 방향
        const FVector Direction = (ForwardDirection * MovementVector.X) + (RightDirection * MovementVector.Y);

        AddActorLocalOffset(Direction * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
    }
}

void AMyPawn::Look(const FInputActionValue& Value)
{
    FVector2D LookAxisVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        // 마우스 좌우 (Yaw)
        float YawInput = -LookAxisVector.X * RotationSensitivity;

        AddActorLocalRotation(FRotator(0.0f, YawInput, 0.0f));

        // 마우스 상하 (Pitch)
        FRotator CurrentRot = SpringArmComp->GetRelativeRotation();
        float NewPitch = FMath::Clamp(CurrentRot.Pitch - (LookAxisVector.Y * RotationSensitivity), -60.0f, 60.0f);

        SpringArmComp->SetRelativeRotation(FRotator(NewPitch, 0.0f, 0.0f));
    }
}