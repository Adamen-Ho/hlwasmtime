#define HL_NAME(n) wasmtime_##n

#include <hl.h>
#undef _GUID
#include "wasmtime/include/wasmtime.h"
#include "wasmtime/include/wasm.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define _CONFIG _ABSTRACT(wasm_config_t)
#define _ENGINE _ABSTRACT(wasm_engine_t)
#define _STORE _ABSTRACT(wasmtime_store_t)
#define _CONTEXT _ABSTRACT(wasmtime_context_t)
#define _WASMFUNC _ABSTRACT(wasmtime_func_t)

HL_PRIM wasm_config_t *HL_NAME(config_new)()
{
    return wasm_config_new();
}

DEFINE_PRIM(_CONFIG, config_new, _NO_ARG);

HL_PRIM void HL_NAME(config_delete)(wasm_config_t *config)
{
    if (config)
    {
        wasm_config_delete(config);
    }
}

DEFINE_PRIM(_VOID, config_delete, _CONFIG);

HL_PRIM wasm_engine_t *HL_NAME(engine_init)(wasm_config_t *config)
{
    if (config == NULL)
        return wasm_engine_new();
    return wasm_engine_new_with_config(config);
}

DEFINE_PRIM(_ENGINE, engine_init, _CONFIG);

HL_PRIM void HL_NAME(engine_uninit)(wasm_engine_t *engine)
{
    wasm_engine_delete(engine);
}

DEFINE_PRIM(_VOID, engine_uninit, _ENGINE);

HL_PRIM void HL_NAME(set_config_opt_level)(wasm_config_t *config, int level)
{
    wasmtime_config_cranelift_opt_level_set(config, (wasmtime_opt_level_t)level);
}

DEFINE_PRIM(_VOID, set_config_opt_level, _CONFIG _I32);

HL_PRIM void HL_NAME(set_comp_strat)(wasm_config_t *config, int level)
{
    wasmtime_config_strategy_set(config, (wasmtime_strategy_t)level);
}

DEFINE_PRIM(_VOID, set_comp_strat, _CONFIG _I32);

HL_PRIM void HL_NAME(set_regalloc_alg)(wasm_config_t *config, int level)
{
    wasmtime_config_cranelift_regalloc_algorithm_set(config, (wasmtime_regalloc_algorithm_t)level);
}

DEFINE_PRIM(_VOID, set_regalloc_alg, _CONFIG _I32);

HL_PRIM wasmtime_store_t *HL_NAME(create_wasm_store)(wasm_engine_t *engine)
{
    return wasmtime_store_new(engine, NULL, NULL);
}

DEFINE_PRIM(_STORE, create_wasm_store, _ENGINE);

HL_PRIM void HL_NAME(delete_wasm_store)(wasmtime_store_t *store)
{
    wasmtime_store_delete(store);
}

DEFINE_PRIM(_VOID, delete_wasm_store, _STORE);

HL_PRIM wasmtime_context_t *HL_NAME(create_wasm_context)(wasmtime_store_t *store)
{
    return wasmtime_store_context(store);
}

DEFINE_PRIM(_CONTEXT, create_wasm_context, _STORE);

// this tells wasm to automatically clean up the environment
static void func_finalizer(void *env)
{
    if (env != NULL)
    {
        vclosure *to_closure = (vclosure *)env;
        hl_remove_root(to_closure);
        free(to_closure);
    }
}

static wasm_trap_t *hashlink_callback(void *env, wasmtime_caller_t *caller, const wasmtime_val_t *args, size_t nargs, wasmtime_val_t *results, size_t nresults)
{
    vclosure *to_closure = (vclosure *)env;
    assert(to_closure != NULL);
    switch (to_closure->t->kind)
    {
    case HFUN:
        if (nargs == 0)
        {
            bool oh_shit_oh_fuck;
            vdynamic *ret = hl_dyn_call_safe(to_closure, NULL, nargs, &oh_shit_oh_fuck);
            if (oh_shit_oh_fuck)
            {
                hl_print_uncaught_exception(ret);
                const char *thing = "Uncaught exception in Haxe Host.\n";
                return wasmtime_trap_new(thing, strlen(thing));
            }
        }
        else
        {
            const char *thing = "Arguments not implemented yet!\n";
            return wasmtime_trap_new(thing, strlen(thing));
        }
        break;
    default:
        const char *thing = "FATAL ERORR: VCLOSURE DID NOT PROVIDE FUNCTION\n";
        return wasmtime_trap_new(thing, strlen(thing));
    }
    return NULL;
}

HL_PRIM void HL_NAME(context_register_func)(wasmtime_context_t *context, vclosure *haxe_func)
{
    wasm_functype_t *functype = wasm_functype_new_0_0();
    wasmtime_func_t *func = (wasmtime_func_t *)hl_gc_alloc_noptr(sizeof(wasmtime_func_t));
    wasmtime_func_new(context, functype, hashlink_callback, haxe_func, func_finalizer, func);
    wasm_functype_delete(functype);

    return;
}

DEFINE_PRIM(_VOID, context_register_func, _CONTEXT _FUN(_VOID, _NO_ARG));

static void exit_with_error(const char *message, wasmtime_error_t *error, wasm_trap_t *trap);

static wasm_trap_t *something_callback(void *env, wasmtime_caller_t *caller, const wasmtime_val_t *args, size_t nargs, wasmtime_val_t *results, size_t nresults)
{
    (void)env;
    (void)caller;
    (void)args;
    (void)nargs;
    (void)results;
    (void)nresults;
    printf("Hello from WebAssembly!\n");
    return NULL;
}

// there are gonna be a lot of comments here cause i don't really know what i'm doing

// code adapated from wasmtime example C usage.
//  https://docs.wasmtime.dev/examples-hello-world.html
//  accessed 12-18-2026

int test_wat_script(const char *filepath)
{
    // the compilation context. .wat files are compiled by this engine.
    wasm_engine_t *engine = wasm_engine_new();
    assert(engine != NULL);

    // the place in memory where compiled wasm modules will live.
    wasmtime_store_t *store = wasmtime_store_new(engine, NULL, NULL);
    assert(store != NULL);

    // no clue what this does
    wasmtime_context_t *context = wasmtime_store_context(store);

    printf("checking file: [%s]\n", filepath);

    FILE *file = fopen(filepath, "rb");
    assert(file != NULL);
    fseek(file, 0L, SEEK_END); //?????
    size_t file_size = (size_t)ftell(file);
    fseek(file, 0L, SEEK_SET); //????

    // i THINK this is the file turned into bytes. idk.
    wasm_byte_vec_t wat;

    // prepare the file to have data streamed into it?
    wasm_byte_vec_new_uninitialized(&wat, file_size);

    // stream data into the file probably
    if (file_size > 0 && fread(wat.data, 1, file_size, file) != file_size)
    {
        printf("[WASMTIME WARNING] Error loading .wat script at %s\n", filepath);
        printf("File size is: %d\n", file_size);
        ferror(file);
        feof(file);
        fclose(file);
        wasm_byte_vec_delete(&wat);
        return 1;
    }
    fclose(file);

    // this is where the .wat will live after it is parsed into .wasm.
    wasm_byte_vec_t wasm;
    wasmtime_error_t *error = wasmtime_wat2wasm(wat.data, wat.size, &wasm);
    if (error != NULL)
    {
        exit_with_error("Failed to parse wat", error, NULL);
    }

    // we dont need to load the bytes of this file in memory anymore.
    wasm_byte_vec_delete(&wat);

    printf("Compiling module at %s\n", filepath);
    wasmtime_module_t *module = NULL;
    error = wasmtime_module_new(engine, (uint8_t *)wasm.data, wasm.size, &module);
    wasm_byte_vec_delete(&wasm);
    if (error != NULL)
    {
        exit_with_error("Failed to compile module", error, NULL);
    }

    wasm_functype_t *something_ty = wasm_functype_new_0_0();
    wasmtime_func_t func;
    wasmtime_func_new(context, something_ty, something_callback, NULL, NULL, &func);
    wasm_functype_delete(something_ty);

    wasm_trap_t *trap = NULL;
    wasmtime_instance_t instance;
    wasmtime_extern_t import;
    import.kind = WASMTIME_EXTERN_FUNC;
    import.of.func = func;
    error = wasmtime_instance_new(context, module, &import, 1, &instance, &trap);
    if (error != NULL || trap != NULL)
    {
        exit_with_error("Failed to instantiate compiled wasm binary.", error, trap);
    }

    wasmtime_extern_t run;
    bool ok = wasmtime_instance_export_get(context, &instance, "run", 3, &run);
    assert(ok);
    assert(run.kind == WASMTIME_EXTERN_FUNC);

    // call da function!!!!
    printf("Calling export...\n");
    error = wasmtime_func_call(context, &run.of.func, NULL, 0, NULL, 0, &trap);
    if (error != NULL || trap != NULL)
    {
        exit_with_error("failed to call function", error, trap);
    }

    // we did it.
    wasmtime_module_delete(module);
    wasmtime_store_delete(store);
    wasm_engine_delete(engine);

    return 0;
}

HL_PRIM int HL_NAME(testWatScript)(const char *filepath)
{
    return test_wat_script(filepath);
}

DEFINE_PRIM(_I32, testWatScript, _BYTES);

static void exit_with_error(const char *message, wasmtime_error_t *error,
                            wasm_trap_t *trap)
{
    fprintf(stderr, "error: %s\n", message);
    wasm_byte_vec_t error_message;
    if (error != NULL)
    {
        wasmtime_error_message(error, &error_message);
        wasmtime_error_delete(error);
    }
    else
    {
        wasm_trap_message(trap, &error_message);
        wasm_trap_delete(trap);
    }
    fprintf(stderr, "%.*s\n", (int)error_message.size, error_message.data);
    wasm_byte_vec_delete(&error_message);
    exit(1);
}