package wasmtime;

@:allow(Context)
typedef NativeStore = hl.Abstract<"wasmtime_store_t">;

class Store {
	@:allow(Context)
	var handle:NativeStore;
	var contexts(default, never):Array<Context> = [];

	public function new(engine:Engine) {
		@:privateAccess
		this.handle = _createWasmStore(engine.handle);
	}

	public function delete() {
		_deleteWasmStore(this.handle);
		for (context in contexts) {
			@:privateAccess
			context.handle = null;
		}

		while (contexts.length > 0) {
			contexts.pop();
		}
	}

	@:hlNative("wasmtime", "create_wasm_store")
	static function _createWasmStore(engine:hl.Abstract<"wasm_engine_t">):NativeStore {
		return null;
	}

	@:hlNative("wasmtime", "delete_wasm_store")
	static function _deleteWasmStore(store:NativeStore):Void {
		return;
	}
}
