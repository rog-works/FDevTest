// @tranp.meta: {"version":"0.9.25","module":{"hash":"80c7073b2bb148223f93269152968578","path":"App.Main.Example.Reflection.ExampleReflectionRefAssign"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionScalar.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflections.h"
#include "CoreMinimal.h"
#include "ExampleReflectionRefAssign.generated.h"
// #include "typing.h"
// #include "tranp/app/compatible/python/embed.h"
/** UExampleReflectionRefAssign */
UCLASS()
class FDEVTEST_API UExampleReflectionRefAssign : public UObject {
	GENERATED_BODY()
	public: UPROPERTY() int n;
	public:
	/** __init__ */
	UExampleReflectionRefAssign() : UObject(), n(0) {}
	public:
	/** run */
	static void run() {
		// リフレクションを生成
		UExampleReflectionRefAssign* obj = NewObject<UExampleReflectionRefAssign>();
		TSharedPtr<FDevReflectionObject, ESPMode::NotThreadSafe> obj_ref = FDevReflections::from_object(obj);
		// 入力値を生成
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> value = FDevReflections::new_int(10);
		// プロパティーに代入
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under = obj_ref->under_of("n");
		under->assign((value).Get());
		// 代入結果の検証
		check(10 == StaticCastSharedPtr<FDevReflectionScalar>(under)->get_int());
	}
};
