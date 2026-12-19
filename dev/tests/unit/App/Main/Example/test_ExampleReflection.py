from unittest import TestCase

from App.Main.Example.Reflection.ExampleReflectionAtom import ExampleReflectionAtom
from App.Main.Example.Reflection.ExampleReflectionEntity import ExampleReflectionEntity
from App.Main.Example.Reflection.ExampleReflectionInvokeInstance import ExampleReflectionInvokeInstance
from App.Main.Example.Reflection.ExampleReflectionInvokeStatic import ExampleReflectionInvokeStatic
from App.Main.Example.Reflection.ExampleReflectionRefAssign import ExampleReflectionRefAssign
from App.Main.Example.Reflection.ExampleReflectionTryCatch import ExampleReflectionTryCatch
from App.Main.Example.Reflection.ExampleReflectionTypeCheck import ExampleReflectionTypeCheck
from compatible.lang.error import Errors


class TestExampleReflection(TestCase):
	def test_reflection_atom(self) -> None:
		ExampleReflectionAtom.run()

	def test_reflection_ref_assign(self) -> None:
		ExampleReflectionRefAssign.run()

	def test_reflection_invoke_instance(self) -> None:
		ExampleReflectionInvokeInstance.run()

	def test_reflection_invoke_static(self) -> None:
		ExampleReflectionInvokeStatic.run()

	def test_reflection_entity(self) -> None:
		ExampleReflectionEntity.run()

	def test_reflection_type_check(self) -> None:
		ExampleReflectionTypeCheck.run()

	def test_reflection_try_catch(self) -> None:
		with self.assertRaises(Errors.IncompatibleConvertion):
			ExampleReflectionTryCatch.run()
