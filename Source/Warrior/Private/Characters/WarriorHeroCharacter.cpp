// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/WarriorHeroCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "Components/Input/WarriorInputComponent.h"
#include "WarriorGameplayTags.h"
#include "AbilitySystem/WarriorAbilitySystemComponent.h"

#include "WarriorDebugHelper.h"

AWarriorHeroCharacter::AWarriorHeroCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);                           // 初始化胶囊体：半径 42、半高 96，决定角色碰撞体积
	bUseControllerRotationPitch = false;                                            // 关闭俯仰跟随控制器旋转
	bUseControllerRotationRoll = false;                                             // 关闭翻滚跟随控制器旋转
	bUseControllerRotationYaw = false;                                              // 关闭偏航跟随控制器旋转，本体旋转交给移动组件

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));   // 创建弹簧臂组件，只能在构造函数中调用
	CameraBoom->SetupAttachment(GetRootComponent());                                // 挂到根组件（胶囊体），建立父子层级
	CameraBoom->TargetArmLength = 200.0f;                                           // 臂长 200，即相机离角色的距离
	CameraBoom->SocketOffset = FVector(0.0f, 55.0f, 65.0f);                         // 末端插槽偏移：右移 55、上移 65，微调机位
	CameraBoom->bUsePawnControlRotation = true;                                     // 弹簧臂跟随控制器（鼠标）旋转，第三人称转头的关键

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));  // 创建相机组件
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);     // 挂到弹簧臂末端插槽
	FollowCamera->bUsePawnControlRotation = false;                                  // 相机自身不再旋转，视角已由弹簧臂处理，避免重复

	GetCharacterMovement()->bOrientRotationToMovement = true;                       // 角色自动朝向移动方向
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);            // 转向速率，Yaw 每秒 500 度，越大转身越快
	GetCharacterMovement()->MaxWalkSpeed = 400.0f;                                  // 最大行走速度
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.0f;                   // 行走刹车减速度，越大停得越干脆
}

void AWarriorHeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (WarriorAbilitySystemComponent != nullptr && WarriorAttributeSet != nullptr)
	{
		const FString ASCText = FString::Printf(TEXT("Owner Actor: %s, AvatarActor: %s"),
			*WarriorAbilitySystemComponent->GetOwnerActor()->GetActorLabel(),
			*WarriorAbilitySystemComponent->GetAvatarActor()->GetActorLabel());

		Debug::Print(TEXT("Ability system component valid. ") + ASCText, FColor::Green);
		Debug::Print(TEXT("AttributeSet valid. ") + ASCText, FColor::Green);
	}
}

void AWarriorHeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	checkf(InputConfigDataAsset, TEXT("忘记给 InputConfig 赋值有效的数据资产!"));

	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	check(Subsystem);

	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultMappingContext, 0);

	UWarriorInputComponent* WarriorInputComponent = CastChecked<UWarriorInputComponent>(PlayerInputComponent);

	WarriorInputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
	WarriorInputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);
}

void AWarriorHeroCharacter::BeginPlay()
{
	Super::BeginPlay();
	Debug::Print(TEXT("Hello, Unreal Engine!"));
}

void AWarriorHeroCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();
	const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);

	if (MovementVector.Y != 0.0f)
	{
		// 向前移动
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);

		AddMovementInput(ForwardDirection, MovementVector.Y);
	}

	if (MovementVector.X != 0.0f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);

		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AWarriorHeroCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();

	if (LookAxisVector.X != 0.0f)
	{
		AddControllerYawInput(LookAxisVector.X);
	}

	if (LookAxisVector.Y != 0.0f)
	{
		AddControllerPitchInput(LookAxisVector.Y);
	}
}
