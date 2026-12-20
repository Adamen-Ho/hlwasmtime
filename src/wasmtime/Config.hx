package wasmtime;

typedef NativeConfig = hl.Abstract<"wasm_config_t">;

enum abstract CompileStrategy(Int) from Int to Int {
	var AUTO = 0;
	var CRANELIFT = 1;
	var WINCH = 2;
}

// only has effect if using cranelift!
enum abstract OptimizationLevel(Int) from Int to Int {
	var NONE = 0;
	var SPEED = 1;
	var SPEED_AND_SIZE = 2;
}

enum abstract RegallocAlgorithm(Int) from Int to Int {
	var BACKTRACKING = 0; // faster speeds, longer compile times
	var SINGLE_PASS = 1; // faster compile times, but less feature-rich
}

class Config {
	@:allow(wasmtime.Engine)
	var handle:NativeConfig;
	final compStrat:CompileStrategy;
	final regAlg:RegallocAlgorithm;
	final optLvl:OptimizationLevel;

	public function new(?compStrat:CompileStrategy = AUTO, ?regAlg:RegallocAlgorithm = BACKTRACKING, ?optLvl:OptimizationLevel = NONE) {
		this.compStrat = compStrat;
		this.regAlg = regAlg;
		this.optLvl = optLvl;
		this.handle = _configNew();
		setCompStrat(this.handle, compStrat);
		if (compStrat == CRANELIFT) {
			setOptLevel(this.handle, optLvl);
			setRegallocAlg(this.handle, regAlg);
		}
	}

	public function delete():Void {
		if (handle != null)
			Config._configDelete(handle);
		handle = null;
	}

	@:hlNative("wasmtime", "config_new")
	static function _configNew():NativeConfig {
		return null;
	}

	@:hlNative("wasmtime", "config_delete")
	static function _configDelete(c:NativeConfig):Void {
		return;
	}

	@:hlNative("wasmtime", "set_config_opt_level")
	static function setOptLevel(handle:NativeConfig, optLvl:OptimizationLevel) {
		return;
	}

	@:hlNative("wasmtime", "set_comp_strat")
	static function setCompStrat(handle:NativeConfig, compStrat:CompileStrategy) {
		return;
	}

	@:hlNative("wasmtime", "set_regalloc_alg")
	static function setRegallocAlg(handle:NativeConfig, regAlg:RegallocAlgorithm) {
		return;
	}
}
