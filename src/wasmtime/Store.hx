package wasmtime;

typedef NativeStore = hl.Abstract<"wasmtime_store_t">;

class Store {
	var handle:NativeStore;

	public function new(engine:Engine) {
		@:privateAccess
		this.handle = _createWasmStore(engine.handle);
	}

	public function registerCallback(cb:Void->Void) {
		_registerCallback(this.handle, cb);
	}

	@:hlNative("wasmtime", "create_wasm_store")
	static function _createWasmStore(engine:hl.Abstract<"wasm_engine_t">):NativeStore {
		return null;
	}

	@:hlNative("wasmtime", "delete_wasm_store")
	static function _deleteWasmStore(store:NativeStore):Void {
		return;
	}

	@:hlNative("wasmtime", "store_reg_func")
	static function _registerCallback(store:NativeStore, cb:Void->Void):Void {
		return;
	}
}
