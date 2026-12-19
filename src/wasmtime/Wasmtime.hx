package wasmtime;

import hl.Bytes;
import haxe.io.Bytes as HXBytes;

class Wasmtime {
	@:hlNative("wasmtime", "testWatScript")
	static function _testWatScript(filepath:Bytes):Int {
		return 0;
	}

	public static function testWatScript(filepath:String) {
		var toUTF8 = HXBytes.ofString(filepath + "\x00", UTF8);
		return _testWatScript(toUTF8.getData());
	}
}
