package wasmtime;

typedef NativeLinker = hl.Abstract<"wasmtime_linker_t">;

class Linker {
	var handle:NativeLinker;

	public function new() {}
}
