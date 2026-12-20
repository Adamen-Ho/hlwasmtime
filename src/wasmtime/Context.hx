package wasmtime;

typedef NativeContext = hl.Abstract<"wasmtime_context_t">;

// ideally, the only reference to Context objects would be within the parent's store.
// contexts should not be shared between stores.
class Context {
	var handle:NativeContext;
	final parentStore:Store;

	public function new(store:Store) {
		@:privateAccess this.handle = _createWasmContext(store.handle);
		@:privateAccess store.contexts.push(this);
		this.parentStore = store;
	}

	@:hlNative("wasmtime", "create_wasm_context")
	static function _createWasmContext(store:hl.Abstract<"wasmtime_store_t">):NativeContext {
		return null;
	}
}
