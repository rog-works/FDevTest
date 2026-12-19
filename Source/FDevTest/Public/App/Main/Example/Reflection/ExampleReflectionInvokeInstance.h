// @tranp.meta: {"version":"0.9.25","module":{"hash":"0c38b83d69f7849c05761ee10b2c6741","path":"App.Main.Example.Reflection.ExampleReflectionInvokeInstance"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionScalar.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflections.h"
#include "CoreMinimal.h"
#include "ExampleReflectionInvokeInstance.generated.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/** UExampleReflectionInvokeInstance */
UCLASS()
class FDEVTEST_API UExampleReflectionInvokeInstance : public UObject {
	GENERATED_BODY()
	public:
	/** min */
	UFUNCTION()
	int min(int a, int b) {
		return a < b ? a : b;
	}
	public:
	/** invoke */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> invoke(UObject* obj, const FString& method_name, const TArray<FDevIReflection*>& args) {
		// メソッドコールを生成
		TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> calls = FDevReflections::for_method(obj, method_name);
		// 引数を設定
		for (auto index = 0; index < calls->length(); index += 1) {
			calls->under_at(index)->assign(args[index]);
		}
		// メソッドコール
		calls->invoke();
		// 戻り値を返却 ※この関数を抜けた時点でcallsはメモリー上から破棄
		return calls->result();
	}
	public:
	/** run */
	static void run() {
		// 引数を生成
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> a = FDevReflections::new_int(10);
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> b = FDevReflections::new_int(100);
		TArray<FDevIReflection*> args = {
			{(a).Get()},
			{(b).Get()},
		};
		// 関数経由でメソッドの戻り値を取得
		UExampleReflectionInvokeInstance* obj = NewObject<UExampleReflectionInvokeInstance>();
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> result = UExampleReflectionInvokeInstance::invoke(obj, "min", args);
		// 戻り値の検証
		check(10 == StaticCastSharedPtr<FDevReflectionScalar>(result)->get_int());
	}
};
