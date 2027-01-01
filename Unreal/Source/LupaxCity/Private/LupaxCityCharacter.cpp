#include "LupaxCityCharacter.h"
#include "LupaxCityVehiclePawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "EngineUtils.h"

ALupaxCityCharacter::ALupaxCityCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->JumpZVelocity = 520.f;
    GetCharacterMovement()->AirControl = 0.25f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->SocketOffset = FVector(0.f, 55.f, 70.f);

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void ALupaxCityCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ALupaxCityCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ALupaxCityCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ALupaxCityCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &ALupaxCityCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ALupaxCityCharacter::JumpPressed);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ALupaxCityCharacter::JumpReleased);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &ALupaxCityCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &ALupaxCityCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ALupaxCityCharacter::TryEnterVehicle);
}

void ALupaxCityCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::X), Value);
}

void ALupaxCityCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::Y), Value);
}

void ALupaxCityCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void ALupaxCityCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
void ALupaxCityCharacter::JumpPressed() { Jump(); }
void ALupaxCityCharacter::JumpReleased() { StopJumping(); }
void ALupaxCityCharacter::StartSprint() { GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; }
void ALupaxCityCharacter::StopSprint() { GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; }

void ALupaxCityCharacter::TryEnterVehicle()
{
    APlayerController* PlayerController = Cast<APlayerController>(GetController());
    if (!PlayerController) return;

    ALupaxCityVehiclePawn* ClosestVehicle = nullptr;
    float ClosestDistance = 900.f;

    for (TActorIterator<ALupaxCityVehiclePawn> It(GetWorld()); It; ++It)
    {
        const float Distance = FVector::Dist(GetActorLocation(), It->GetActorLocation());
        if (Distance < ClosestDistance)
        {
            ClosestDistance = Distance;
            ClosestVehicle = *It;
        }
    }

    if (ClosestVehicle)
    {
        ClosestVehicle->SetDriverCharacter(this);
        SetActorHiddenInGame(true);
        SetActorEnableCollision(false);
        PlayerController->Possess(ClosestVehicle);
    }
}