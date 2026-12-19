from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import NewObject, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UFUNCTION

from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionScalar import ReflectionScalar
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Reflections import Reflections


@Embed.alias('U', prefix=True)
@UCLASS()
class ExampleReflectionInvokeInstance(UObject):
	@UFUNCTION()
	def min(self, a: int, b: int) -> int:
		return a if a < b else b

	@classmethod
	def invoke(cls, obj: CP[UObject], method_name: str, args: list[CP[IReflection]]) -> CSP[IReflection]:
		# メソッドコールを生成
		calls = Reflections.for_method(obj, method_name)
		# 引数を設定
		for index in range(calls.on.length):
			calls.on.under_at(index).on.assign(args[index])
		
		# メソッドコール
		calls.on.invoke()
		# 戻り値を返却 ※この関数を抜けた時点でcallsはメモリー上から破棄
		return calls.on.result()

	@classmethod
	def run(cls) -> None:
		# 引数を生成
		a = Reflections.new_int(10)
		b = Reflections.new_int(100)
		args = [a.addr, b.addr]
		
		# 関数経由でメソッドの戻り値を取得
		obj = NewObject(cls)
		result = ExampleReflectionInvokeInstance.invoke(obj, 'min', args)
		
		# 戻り値の検証
		assert 10 == result.down(ReflectionScalar).on.get_int()
