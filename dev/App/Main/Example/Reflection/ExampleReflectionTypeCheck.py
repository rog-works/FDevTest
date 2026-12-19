from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import NewObject, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS

from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Reflection.Reflections import Reflections


@Embed.alias('U', prefix=True)
@UCLASS()
class ExampleReflectionTypeCheckA(UObject):
	...


@Embed.alias('U', prefix=True)
@UCLASS()
class ExampleReflectionTypeCheckB(ExampleReflectionTypeCheckA):
	...


@Embed.alias('U', prefix=True)
@UCLASS()
class ExampleReflectionTypeCheckC(UObject):
	...


class ExampleReflectionTypeCheck:
	@classmethod
	def run(cls) -> None:
		# インスタンスの準備
		a = NewObject(ExampleReflectionTypeCheckA)
		b = NewObject(ExampleReflectionTypeCheckB)
		c = NewObject(ExampleReflectionTypeCheckC)
		a_ref = Reflections.from_object(a)
		b_ref = Reflections.from_object(b)
		c_ref = Reflections.from_object(c)
		
		# クラスの関連を検証
		assert b_ref.on.is_a(Atoms.from_type(a.on.GetClass()))
		assert b_ref.on.is_a(Atoms.from_type(b.on.GetClass()))
		assert not b_ref.on.is_a(Atoms.from_type(c.on.GetClass()))
		
		# インスタンス同士の型を検証
		assert not b_ref.on.is_same(a_ref.addr)
		assert b_ref.on.is_same(b_ref.addr)
		assert not b_ref.on.is_same(c_ref.addr)
