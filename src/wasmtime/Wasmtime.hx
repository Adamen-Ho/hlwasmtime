import haxe.io.Bytes;

class Wasmtime {
	@:hlNative("wasmtime", "test_wat_script")
	static function _testWatScript(filepath:Bytes) {}

	public static function testWatScript(filepath:String) {
		var toUTF8 = Bytes.ofString(filepath, UTF8);
		_testWatScript(toUTF8);
	}
}
