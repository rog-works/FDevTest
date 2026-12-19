from typing import Annotated

from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import NewObject, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UPROPERTY

from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionScalar import ReflectionScalar
from FDev.Main.Core.Reflection.Reflection.Reflections import Reflections


@Embed.alias('U', prefix=True)
@UCLASS()
class ExampleReflectionRefAssign(UObject):
	n: Annotated[int, UPROPERTY()]
	
	def __init__(self) -> None:
		super().__init__()
		self.n = 0

	@classmethod
	def run(cls) -> None:
		# リフレクションを生成
		obj = NewObject(cls)
		obj_ref = Reflections.from_object(obj)
		
		# 入力値を生成
		value = Reflections.new_int(10)
		
		# プロパティーに代入
		under = obj_ref.on.under_of('n')
		under.on.assign(value.addr)
		
		# 代入結果の検証
		assert 10 == under.down(ReflectionScalar).on.get_int()
