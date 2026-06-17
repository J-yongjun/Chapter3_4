// MyPawn.cpp

#include "MyPawn.h"
#include "MyPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

AMyPawn::AMyPawn()
{
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	SetRootComponent(CapsuleComp);

	SkeletalComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalComp->SetupAttachment(CapsuleComp);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(CapsuleComp);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = true;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;

	PrimaryActorTick.bCanEverTick = false;
}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (AMyPlayerController* PlayerController = Cast<AMyPlayerController>(GetController()))
        {
            if (PlayerController->MoveAction)
            {
                EnhancedInput->BindAction(
                    PlayerController->MoveAction,
                    ETriggerEvent::Triggered,
                    this,
                    &AMyPawn::Move
                );
            }

            if (PlayerController->LookAction)
            {
                EnhancedInput->BindAction(
                    PlayerController->LookAction,
                    ETriggerEvent::Triggered,
                    this,
                    &AMyPawn::Look
                );
            }
        }
    }

    //TObjectPtr<UEnhancedInputComponent> EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    //if (EnhancedInput == nullptr) return;

    //TObjectPtr<AMyPlayerController> PlayerController = Cast<AMyPlayerController>(GetController());
    //if (PlayerController == nullptr) return;

    //if (PlayerController->MoveAction)
    //{
    //    EnhancedInput->BindAction(
    //        PlayerController->MoveAction,
    //        ETriggerEvent::Triggered,
    //        this,
    //        &AMyPawn::Move
    //    );
    //}

    //if (PlayerController->LookAction)
    //{
    //    EnhancedInput->BindAction(
    //        PlayerController->LookAction,
    //        ETriggerEvent::Triggered,
    //        this,
    //        &AMyPawn::Look
    //    );
    //}
}

void AMyPawn::Move(const FInputActionValue& value)
{
    const FVector2D InputVector = value.Get<FVector2D>();
    const float DeltaTime = GetWorld()->GetDeltaSeconds();

    // InputVector.X : W/S 입력 (전/후) -> Pawn 로컬 X축(Forward)
    // InputVector.Y : A/D 입력 (좌/우) -> Pawn 로컬 Y축(Right)

    // const FVector LocalOffset = FVector(InputVector.X, InputVector.Y, 0.0f) * MoveSpeed * DeltaTime;
    // AddActorLocalOffset(LocalOffset, true);

    FVector ForwardDirection = FVector::ForwardVector * InputVector.X * DeltaTime * MoveSpeed;
    FVector RightDirection = FVector::RightVector * InputVector.Y * DeltaTime * MoveSpeed;

    FVector FinalMove = ForwardDirection + RightDirection;

    AddActorLocalOffset(FinalMove);
}

void AMyPawn::Look(const FInputActionValue& value)
{
    const FVector2D LookInput = value.Get<FVector2D>();
    const float DeltaTime = GetWorld()->GetDeltaSeconds();

    // LookInput.X : 마우스 좌우 이동 -> Yaw
    // LookInput.Y : 마우스 상하 이동 -> Pitch
    const float YawDelta = LookInput.X * LookSpeed * DeltaTime;
    const float PitchDelta = LookInput.Y * LookSpeed * DeltaTime;

    // FRotator(Pitch, Yaw, Roll) 순서
    AddActorLocalRotation(FRotator(0.0f, YawDelta, 0.0f));

    SpringArmComp->AddLocalRotation(FRotator(PitchDelta, 0.0f, 0.0f));
}