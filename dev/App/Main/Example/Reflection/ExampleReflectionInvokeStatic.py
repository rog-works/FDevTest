from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UFUNCTION
from UE5.Engine.Kismet.BlueprintFunctionLibrary import BlueprintFunctionLibrary

from FDev.Main.Core.Logs import Logs
from FDev.Main.Core.Reflection.Reflection.Reflections import Reflections


@Embed.alias('U', prefix=True)
@UCLASS()
class ExampleReflectionInvokeStatic(BlueprintFunctionLibrary):
	@classmethod
	@UFUNCTION()
	def print(cls, message: str) -> None:
		Logs.frontend(cls.print, message)

	@classmethod
	def run(cls) -> None:
		# メソッドコールを生成
		type_var = Reflections.from_uclass(cls.StaticClass())
		calls = type_var.on.invocation(cls.print.__name__)
		
		# 引数の設定
		message = Reflections.new_string('hoge')
		calls.on.under_at(0).on.assign(message.addr)
		
		# メソッドコール
		calls.on.invoke()
