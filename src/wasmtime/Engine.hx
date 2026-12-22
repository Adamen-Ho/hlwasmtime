package wasmtime;

import hl.Bytes;
import haxe.io.Bytes as HXBytes;

typedef NativeEngine = hl.Abstract<"wasm_engine_t">;

class Engine {
	public static var instance(default, null):Engine;

	var handle:NativeEngine;

	public static function init(?config:Config) {
		if (instance != null)
			throw new haxe.Exception("WASMTIME Engine already initialized!");
		instance = new Engine(config);
		if (config != null)
			config.handle = null; // Engine consumes config pointer
	}

	public static function uninit() {
		if (instance == null)
			return;
		_engineUninit(instance.handle);
		instance.handle = null;
		instance = null;
	}

	private function new(?config:Config) {
		handle = _engineInit(config?.handle);
	}

	@:hlNative("wasmtime", "engine_init")
	private static function _engineInit(?c:hl.Abstract<"wasm_config_t">):NativeEngine {
		return null;
	}

	@:hlNative("wasmtime", "engine_uninit")
	private static function _engineUninit(e:NativeEngine) {
		return;
	}
}
