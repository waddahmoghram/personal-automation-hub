#include "personal_automation_hub/personal_automation_hub.h"

#include <stdint.h>
#include <string.h>

/* Typed pointers pin each revision 2 signature at compile time; calls with no runtime need no files. */
static int revision_two(void)
{
    pah_status (*call_outcome)(pah_runtime *, const uint8_t *, size_t, pah_origin, pah_outcome *, pah_buffer *) = pah_runtime_call_outcome;
    pah_status (*approval)(pah_runtime *, const uint8_t *, size_t, pah_buffer *) = pah_runtime_approval;
    pah_status (*actions)(pah_runtime *, const uint8_t *, size_t, pah_buffer *) = pah_runtime_actions;
    pah_status (*reconcile)(pah_runtime *, const uint8_t *, size_t, pah_buffer *) = pah_runtime_reconcile;
    pah_status (*kill_switch)(pah_runtime *, int32_t, pah_buffer *) = pah_runtime_kill_switch;
    pah_status (*backup)(pah_runtime *, const uint8_t *, size_t, pah_buffer *) = pah_runtime_backup;
    pah_status (*purge)(pah_runtime *, int32_t, pah_buffer *) = pah_runtime_purge;
    pah_status (*verify)(const uint8_t *, size_t, pah_buffer *) = pah_verify_backup;
    void (*cancel)(pah_runtime *) = pah_runtime_cancel;
    pah_buffer output = {0, 0};
    pah_outcome outcome;
    int failed = 0;
    if (PAH_ABI_REVISION < 2U || pah_abi_revision() != PAH_ABI_REVISION || sizeof(outcome.approval_id) != 33 || sizeof(outcome.action_id) != 33)
    {
        return 1;
    }
    if (PAH_OUTCOME_OK != 0 || PAH_OUTCOME_PENDING != 1 || PAH_OUTCOME_DENIED != 2 || PAH_OUTCOME_INVALID != 3 || PAH_OUTCOME_ERROR != 4)
    {
        return 1;
    }
    if (PAH_EFFECT_NONE != 0 || PAH_EFFECT_RETURNED != 1 || PAH_EFFECT_CONFIRMED != 2 || PAH_EFFECT_UNCONFIRMED != 3 || PAH_EFFECT_UNKNOWN != 4 ||
        PAH_EFFECT_FAILED != 5)
    {
        return 1;
    }
    memset(&outcome, 0x7f, sizeof(outcome));
    failed = call_outcome(0, 0, 0, PAH_ASSISTANT, &outcome, &output) != PAH_INVALID_ARGUMENT || outcome.status != PAH_OUTCOME_ERROR ||
             outcome.effect != PAH_EFFECT_NONE || outcome.approval_id[0] != '\0' || outcome.action_id[0] != '\0';
    pah_buffer_free(&output);
    failed = failed || call_outcome(0, 0, 0, PAH_ASSISTANT, 0, &output) != PAH_INVALID_ARGUMENT;
    pah_buffer_free(&output);
    failed = failed || approval(0, (const uint8_t *)"x", 1, &output) != PAH_INVALID_ARGUMENT;
    pah_buffer_free(&output);
    failed = failed || actions(0, 0, 0, &output) != PAH_INVALID_ARGUMENT;
    pah_buffer_free(&output);
    failed = failed || reconcile(0, 0, 0, &output) != PAH_INVALID_ARGUMENT;
    pah_buffer_free(&output);
    failed = failed || kill_switch(0, -1, &output) != PAH_INVALID_ARGUMENT;
    pah_buffer_free(&output);
    failed = failed || kill_switch(0, 7, &output) != PAH_INVALID_ARGUMENT;
    pah_buffer_free(&output);
    failed = failed || backup(0, 0, 0, &output) != PAH_INVALID_ARGUMENT;
    pah_buffer_free(&output);
    failed = failed || purge(0, 1, &output) != PAH_INVALID_ARGUMENT;
    pah_buffer_free(&output);
    failed = failed || verify(0, 1, &output) != PAH_INVALID_ARGUMENT;
    pah_buffer_free(&output);
    cancel(0);
    return failed || output.data != 0 || output.length != 0;
}

int main(void)
{
    pah_buffer output = {0, 0};
    if (sizeof(pah_status) != sizeof(int32_t) || sizeof(pah_origin) != sizeof(int32_t))
    {
        return 1;
    }
    if (pah_abi_version() != PAH_ABI_VERSION || pah_runtime_catalog(0, &output) != PAH_INVALID_ARGUMENT)
    {
        pah_buffer_free(&output);
        return 1;
    }
    pah_buffer_free(&output);
    pah_buffer_free(&output);
    if (output.data != 0 || output.length != 0)
    {
        return 1;
    }
    return revision_two();
}
