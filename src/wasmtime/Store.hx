package wasmtime;

typedef NativeStore = hl.Abstract<"wasmtime_store_t">;

class Store {
	var handle:NativeStore;

	public function new(engine:Engine) {
		this.handle = _createWasmStore(engine.handle);
	}

	@:hlNative("wasmtime", "create_wasm_store")
	function _createWasmStore(engine:NativeEngine):NativeStore {
		return null;
	}
}
