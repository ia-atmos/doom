#include "atmos.h"


const char* atm_files[] = {
    "/tmp/claude-0/s/518240178206/scratchpad/proto/t.atm",
};


static AVal atm_G24_T;
static AVal atm_G25_args;

static AVal atm_K[1];

static void atm_consts_init (void) {
}

static AStatus atm_T1 (ATask* t, ATrail* tr, AKind k);
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k);

// line 1
static AStatus atm_T1 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    switch (tr->pc) {
        case 1: goto AW_1;
    }
    {
        a_depth = D + 0;
        a_clr(&t->ret);
CL_1: A_UNUSED;
        a_depth = D + 0;
LW_1: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 0;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_1;
        }
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_take(&t->ret, 0);
        a_pay_clear();
    }
    return st;
}

static const ATrailD atm_P1_T[] = {
    { atm_T1, -1, -1, -1, 0 },
};
static const AProto atm_P1 = { 1, 0, 0, 1, atm_P1_T };

// line 1
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    int n2 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
    }
    {
        a_depth = D + 0;
#line 1 "/tmp/claude-0/s/518240178206/scratchpad/proto/t.atm"
        a_lin = 1;
        a_set(&L[1], a_task(&atm_P1, 0));
        a_lin = 1;
        a_name(L[1], 1);
        if ((st = a_chk_store(L[1], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G24_T, &L[1]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 2 "/tmp/claude-0/s/518240178206/scratchpad/proto/t.atm"
        a_lin = 2;
        a_set(&L[2], a_tab());
        n0 = a_args_unpack(L[0]);
        if ((st = a_tab_fill(L[2], 0, n0)) != A_OK) goto CL_1;
        a_lin = 2;
        a_mov(&atm_G25_args, &L[2]);
        a_name(atm_G25_args, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 3 "/tmp/claude-0/s/518240178206/scratchpad/proto/t.atm"
        a_lin = 3;
        a_set(&L[3], a_tab());
        a_born(L[3], a_int((AInt)0ULL));
        if ((st = a_setindex(L[3], a_int(0), a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_pushm(&L[3]);
        n2 = 1;
        {
            int b = a_top - n2;
            a_lin = 3;
            if ((st = a_call(atm_G25_args, b)) != A_OK) goto CL_1;
            n1 = a_top - b;
        }
        {
            int b = a_top - n1;
            a_lin = 3;
            if ((st = a_call(atm_g_print, b)) != A_OK) goto CL_1;
            a_settop(b);
        }
CL_1: A_UNUSED;
        a_depth = D + 0;
LW_1: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 3;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_1;
        }
        a_clrs(&L[1], 3);
        a_depth = D + -1;
        if (a_ndrop) st = a_drop_flush(st);
        if (st != A_OK) {
            a_settop(base);
            goto CL_0;
        }
    }
    goto CL_0;
CL_0:
    if (st == A_RETURN) {
        st = A_OK;
        a_pay_take(&t->ret, 0);
        a_pay_clear();
    }
    return st;
}

static const ATrailD atm_P0_T[] = {
    { atm_T0, -1, -1, -1, 0 },
};
static const AProto atm_P0 = { 4, 0, 1, 1, atm_P0_T };

AStatus atm_main (void) {
    atm_consts_init();
    return a_main(&atm_P0);
}

void atm_free (void) {
    a_clr(&atm_G25_args);
    a_clr(&atm_G24_T);
    atm_env_quit();
    a_clrs(atm_K, 0);
}
