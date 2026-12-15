#pragma once

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
#if defined(PERSONAL_AUTOMATION_HUB_NATIVE_BUILD)
#define PAH_API __declspec(dllexport)
#else
#define PAH_API __declspec(dllimport)
#endif
#else
#define PAH_API __attribute__((visibility("default")))
#endif

#if defined(__cplusplus)
extern "C"
{
#endif

#define PAH_ABI_VERSION 1U
#define PAH_ABI_REVISION 2U
#define PAH_MAX_INPUT_BYTES (1024U * 1024U)

    typedef struct pah_runtime pah_runtime;

    typedef struct pah_buffer
    {
        uint8_t *data;
        size_t length;
    } pah_buffer;

    typedef int32_t pah_status;

    enum
    {
        PAH_OK = 0,
        PAH_INVALID_ARGUMENT = 1,
        PAH_RUNTIME_ERROR = 2,
        PAH_ALLOCATION_ERROR = 3
    };

    typedef int32_t pah_origin;

    enum
    {
        PAH_ASSISTANT = 0,
        PAH_RULE = 1,
        PAH_HUMAN = 2
    };

    /* Revision 2: typed outcomes. status is the JSON outcome status; effect is derived as specified in
       contracts/README.md. PAH_EFFECT_CONFIRMED means matching software readback, never physical proof. */
    enum
    {
        PAH_OUTCOME_OK = 0,
        PAH_OUTCOME_PENDING = 1,
        PAH_OUTCOME_DENIED = 2,
        PAH_OUTCOME_INVALID = 3,
        PAH_OUTCOME_ERROR = 4
    };

    enum
    {
        PAH_EFFECT_NONE = 0,
        PAH_EFFECT_RETURNED = 1,
        PAH_EFFECT_CONFIRMED = 2,
        PAH_EFFECT_UNCONFIRMED = 3,
        PAH_EFFECT_UNKNOWN = 4,
        PAH_EFFECT_FAILED = 5
    };

    typedef struct pah_outcome
    {
        int32_t status;
        int32_t effect;
        char approval_id[33];
        char action_id[33];
    } pah_outcome;

    PAH_API uint32_t pah_abi_version(void);
    PAH_API uint32_t pah_abi_revision(void);
    PAH_API pah_status pah_runtime_create(const uint8_t *configuration, size_t length, pah_runtime **output, pah_buffer *error);
    PAH_API void pah_runtime_destroy(pah_runtime *runtime);
    PAH_API pah_status pah_runtime_catalog(pah_runtime *runtime, pah_buffer *output);
    PAH_API pah_status pah_runtime_call(pah_runtime *runtime, const uint8_t *request, size_t length, pah_origin origin, pah_buffer *output);
    PAH_API pah_status pah_runtime_call_outcome(pah_runtime *runtime, const uint8_t *request, size_t length, pah_origin origin, pah_outcome *outcome,
                                                pah_buffer *report);
    /* Shows one approval with its exact arguments so an operator can review it before approving. */
    PAH_API pah_status pah_runtime_approval(pah_runtime *runtime, const uint8_t *id, size_t length, pah_buffer *output);
    PAH_API pah_status pah_runtime_approve(pah_runtime *runtime, const uint8_t *id, size_t length, pah_buffer *output);
    PAH_API pah_status pah_runtime_deny(pah_runtime *runtime, const uint8_t *id, size_t length, pah_buffer *output);
    PAH_API pah_status pah_runtime_tick(pah_runtime *runtime, pah_buffer *output);
    PAH_API pah_status pah_runtime_rpc(pah_runtime *runtime, const uint8_t *request, size_t length, pah_buffer *output);
    /* Operator interface. actions filter: {"state"?, "limit"?} or {"id"}; reconcile: {"id","resolution","note"}. */
    PAH_API pah_status pah_runtime_actions(pah_runtime *runtime, const uint8_t *filter, size_t length, pah_buffer *output);
    PAH_API pah_status pah_runtime_reconcile(pah_runtime *runtime, const uint8_t *request, size_t length, pah_buffer *output);
    /* mode: -1 reports, 0 turns off, 1 turns on. */
    PAH_API pah_status pah_runtime_kill_switch(pah_runtime *runtime, int32_t mode, pah_buffer *output);
    PAH_API pah_status pah_runtime_backup(pah_runtime *runtime, const uint8_t *path, size_t length, pah_buffer *output);
    PAH_API pah_status pah_runtime_purge(pah_runtime *runtime, int32_t dry_run, pah_buffer *output);
    PAH_API pah_status pah_verify_backup(const uint8_t *path, size_t length, pah_buffer *output);
    /* Thread-safe, lock-free cancellation of web transfers in the call currently running on runtime. */
    PAH_API void pah_runtime_cancel(pah_runtime *runtime);
    PAH_API void pah_buffer_free(pah_buffer *buffer);

#if defined(__cplusplus)
}
#endif
