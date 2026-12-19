from typing import Annotated

from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import NewObject, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UPROPERTY

from compatible.lang.error import CoreError
from FDev.Main.Core.Logs import Logs
from FDev.Main.Core.Reflection.Reflection.Reflections import Reflections


@Embed.alias('U', prefix=True)
@UCLASS()
class ExampleReflectionTryCatch(UObject):
	name: Annotated[str, UPROPERTY()]

	def __init__(self) -> None:
		super().__init__()
		self.name = ''

	@classmethod
	def run(cls) -> None:
		obj = NewObject(cls)
		obj_ref = Reflections.from_object(obj)
		under = obj_ref.on.under_of('name')
		
		value = Reflections.new_int(0)
		
		try:
			# 代入する値に互換性がないためエラーが発生
			under.on.assign(value.addr)
		except CoreError as e:
			Logs.error(cls.run, e.message())
			raise
