// @tranp.meta: {"version":"0.9.26","module":{"hash":"87d999a9a8060ddd948fb4482cd100d2","path":"App.Main.Example.Reflection.ExampleReflectionInvokeStatic"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/ObjectMacros.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "FDev/Main/Core/Core.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflections.h"
#include "ExampleReflectionInvokeStatic.generated.h"
// #include "tranp/app/compatible/python/embed.h"
/** UExampleReflectionInvokeStatic */
UCLASS()
class FDEVTEST_API UExampleReflectionInvokeStatic : public UBlueprintFunctionLibrary {
	GENERATED_BODY()
	public:
	/** print */
	UFUNCTION()
	static void print(const FString& message) {
		log_info(Logs::Flags::frontend, "[#frontend] [UExampleReflectionInvokeStatic::print]: %s", *message);
	}
	public:
	/** run */
	static void run() {
		// メソッドコールを生成
		TSharedPtr<FDevReflectionTypeVar, ESPMode::NotThreadSafe> type_var = FDevReflections::from_uclass(UExampleReflectionInvokeStatic::StaticClass());
		TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> calls = type_var->invocation("print");
		// 引数の設定
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> message = FDevReflections::new_string("hoge");
		calls->under_at(0)->assign((message).Get());
		// メソッドコール
		calls->invoke();
	}
};
