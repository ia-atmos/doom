#include "atmos.h"


const char* atm_files[] = {
    "door.atm",
};


static AVal atm_G24_Door;
static AVal atm_G25_data;
static AVal atm_G26_io;
static AVal atm_G27_to;
static AVal atm_G28_FRACUNIT;
static AVal atm_G30_args;
static AVal atm_G31_mode;
static AVal atm_G32_arg2;
static AVal atm_G33_arg3;
static AVal atm_G34_save;
static AVal atm_G36_stop;
static AVal atm_G37_door;
static AVal atm_G38_t;

static AVal atm_K[25];

static void atm_consts_init (void) {
    atm_K[0] = a_tagn("state", 5);
    atm_K[1] = a_tagn("tic", 3);
    atm_K[2] = a_tagn("ceiling", 7);
    atm_K[3] = a_tagn("speed", 5);
    atm_K[4] = a_tagn("top", 3);
    atm_K[5] = a_tagn("wait", 4);
    atm_K[6] = a_tagn("floor", 5);
    atm_K[7] = a_str_lit("load", 4);
    atm_K[8] = a_tagn("open", 4);
    atm_K[9] = a_tagn("load", 4);
    atm_K[10] = a_tagn("read", 4);
    atm_K[11] = a_tagn("all", 3);
    atm_K[12] = a_tagn("close", 5);
    atm_K[13] = a_tagn("sectors", 7);
    atm_K[14] = a_tagn("door", 4);
    atm_K[15] = a_tagn("Door", 4);
    atm_K[16] = a_tagn("Save", 4);
    atm_K[17] = a_str_lit("save", 4);
    atm_K[18] = a_tagn("number", 6);
    atm_K[19] = a_tagn("path", 4);
    atm_K[20] = a_tagn("done", 4);
    atm_K[21] = a_str_lit("w", 1);
    atm_K[22] = a_tagn("write", 5);
    atm_K[23] = a_tagn("dump", 4);
    atm_K[24] = a_str_lit("\012", 1);
}

static const int16_t atm_J1_0[] = { 0, 1, 2, -1 };
static AStatus atm_T1 (ATask* t, ATrail* tr, AKind k);
static const ALabelD atm_L1[3];
static AStatus atm_T0 (ATask* t, ATrail* tr, AKind k);

// line 14
static AStatus atm_T1 (ATask* t, ATrail* tr, AKind k) {
    AVal* L = t->L;
    AFunc* self A_UNUSED = t->proto;
    int D = t->depth;
    AStatus st = A_OK;
    int base = a_top;
    int n0 A_UNUSED = 0;
    int n1 A_UNUSED = 0;
    int n2 A_UNUSED = 0;
    int go_ A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
        case 4: goto AW_4;
        case 5: goto AW_5;
        case 6: goto AW_6;
        case 7: goto AW_7;
    }
    a_lin = 14;
    a_name_arg(L[0], D);
    {
        a_depth = D + 0;
#line 15 "door.atm"
        a_lin = 15;
        if ((st = a_index(&L[1], L[0], atm_K[0])) != A_OK) goto CL_1;
        a_lin = 15;
        st = a_goto(t, L[1], atm_L1, 3, atm_J1_0);
        a_clr(&L[1]);
        if (st != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 16 "door.atm"
        a_lin = 16;
AW_1:
        base = a_top;
        a_lin = 16;
        a_depth = D + 0;
        if ((st = a_label(t, tr, 1)) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 17 "door.atm"
        a_lin = 17;
        while (1) {
            {
                a_depth = D + 1;
#line 18 "door.atm"
                a_lin = 18;
                a_lin = 18;
                st = a_await_val(tr, atm_K[1]);
                if (st == A_AWAIT) {
                    tr->pc = 2;
                    return A_AWAIT;
AW_2:
                    base = a_top;
                    a_lin = 18;
                    a_depth = D + 1;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_4;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 19 "door.atm"
                a_lin = 19;
                if ((st = a_index(&L[2], L[0], atm_K[2])) != A_OK) goto CL_4;
                if ((st = a_index(&L[3], L[0], atm_K[3])) != A_OK) goto CL_4;
                if ((st = a_add(&L[4], L[2], L[3])) != A_OK) goto CL_4;
                a_clr(&L[2]);
                a_clr(&L[3]);
                if ((st = a_index(&L[5], L[0], atm_K[4])) != A_OK) goto CL_4;
                if ((st = a_lt(&L[6], L[5], L[4])) != A_OK) goto CL_4;
                a_clr(&L[4]);
                a_clr(&L[5]);
                n0 = 0;
                if (a_truthy(L[6])) {
                    a_pay_clear();
                    a_pay_addc(L[6]);
                    st = A_BREAK;
                    goto CL_4;
                }
                a_settop(a_top - n0);
                a_clr(&L[6]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_4;
#line 20 "door.atm"
                a_lin = 20;
                if ((st = a_index(&L[7], L[0], atm_K[2])) != A_OK) goto CL_4;
                if ((st = a_index(&L[8], L[0], atm_K[3])) != A_OK) goto CL_4;
                if ((st = a_add(&L[9], L[7], L[8])) != A_OK) goto CL_4;
                a_clr(&L[7]);
                a_clr(&L[8]);
                a_lin = 20;
                if ((st = a_setindex(L[0], atm_K[2], L[9])) != A_OK) goto CL_4;
                a_clr(&L[9]);
CL_4: A_UNUSED;
                a_depth = D + 1;
                a_clrs(&L[2], 8);
                a_depth = D + 0;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_clear();
                    goto LE_2;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_3;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_3: ;
        }
LE_2: ;
        tr->lab = -1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 22 "door.atm"
        a_lin = 22;
        if ((st = a_index(&L[10], L[0], atm_K[4])) != A_OK) goto CL_1;
        a_lin = 22;
        if ((st = a_setindex(L[0], atm_K[2], L[10])) != A_OK) goto CL_1;
        a_clr(&L[10]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 23 "door.atm"
        a_lin = 23;
        a_lin = 23;
        if ((st = a_setindex(L[0], atm_K[5], a_int((AInt)150ULL))) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 24 "door.atm"
        a_lin = 24;
AW_3:
        base = a_top;
        a_lin = 24;
        a_depth = D + 0;
        if ((st = a_label(t, tr, 2)) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 25 "door.atm"
        a_lin = 25;
        while (1) {
            {
                a_depth = D + 1;
#line 26 "door.atm"
                a_lin = 26;
                a_lin = 26;
                st = a_await_val(tr, atm_K[1]);
                if (st == A_AWAIT) {
                    tr->pc = 4;
                    return A_AWAIT;
AW_4:
                    base = a_top;
                    a_lin = 26;
                    a_depth = D + 1;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_7;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_7;
#line 27 "door.atm"
                a_lin = 27;
                if ((st = a_index(&L[11], L[0], atm_K[5])) != A_OK) goto CL_7;
                if ((st = a_sub(&L[12], L[11], a_int((AInt)1ULL))) != A_OK) goto CL_7;
                a_clr(&L[11]);
                a_lin = 27;
                if ((st = a_setindex(L[0], atm_K[5], L[12])) != A_OK) goto CL_7;
                a_clr(&L[12]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_7;
#line 28 "door.atm"
                a_lin = 28;
                if ((st = a_index(&L[13], L[0], atm_K[5])) != A_OK) goto CL_7;
                if ((st = a_eqop(&L[14], L[13], a_int((AInt)0ULL), 0)) != A_OK) goto CL_7;
                a_clr(&L[13]);
                n1 = 0;
                if (a_truthy(L[14])) {
                    a_pay_clear();
                    a_pay_addc(L[14]);
                    st = A_BREAK;
                    goto CL_7;
                }
                a_settop(a_top - n1);
                a_clr(&L[14]);
CL_7: A_UNUSED;
                a_depth = D + 1;
                a_clrs(&L[11], 4);
                a_depth = D + 0;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_clear();
                    goto LE_5;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_6;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_6: ;
        }
LE_5: ;
        tr->lab = -2;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 30 "door.atm"
        a_lin = 30;
AW_5:
        base = a_top;
        a_lin = 30;
        a_depth = D + 0;
        if ((st = a_label(t, tr, 3)) != A_OK) goto CL_1;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 31 "door.atm"
        a_lin = 31;
        while (1) {
            {
                a_depth = D + 1;
#line 32 "door.atm"
                a_lin = 32;
                a_lin = 32;
                st = a_await_val(tr, atm_K[1]);
                if (st == A_AWAIT) {
                    tr->pc = 6;
                    return A_AWAIT;
AW_6:
                    base = a_top;
                    a_lin = 32;
                    a_depth = D + 1;
                    st = a_resumed(tr, k);
                }
                if (st != A_OK) goto CL_10;
                a_pay_clear();
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_10;
#line 33 "door.atm"
                a_lin = 33;
                if ((st = a_index(&L[15], L[0], atm_K[2])) != A_OK) goto CL_10;
                if ((st = a_index(&L[16], L[0], atm_K[3])) != A_OK) goto CL_10;
                if ((st = a_sub(&L[17], L[15], L[16])) != A_OK) goto CL_10;
                a_clr(&L[15]);
                a_clr(&L[16]);
                if ((st = a_index(&L[18], L[0], atm_K[6])) != A_OK) goto CL_10;
                if ((st = a_lt(&L[19], L[17], L[18])) != A_OK) goto CL_10;
                a_clr(&L[17]);
                a_clr(&L[18]);
                n2 = 0;
                if (a_truthy(L[19])) {
                    a_pay_clear();
                    a_pay_addc(L[19]);
                    st = A_BREAK;
                    goto CL_10;
                }
                a_settop(a_top - n2);
                a_clr(&L[19]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_10;
#line 34 "door.atm"
                a_lin = 34;
                if ((st = a_index(&L[20], L[0], atm_K[2])) != A_OK) goto CL_10;
                if ((st = a_index(&L[21], L[0], atm_K[3])) != A_OK) goto CL_10;
                if ((st = a_sub(&L[22], L[20], L[21])) != A_OK) goto CL_10;
                a_clr(&L[20]);
                a_clr(&L[21]);
                a_lin = 34;
                if ((st = a_setindex(L[0], atm_K[2], L[22])) != A_OK) goto CL_10;
                a_clr(&L[22]);
CL_10: A_UNUSED;
                a_depth = D + 1;
                a_clrs(&L[15], 8);
                a_depth = D + 0;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_clear();
                    goto LE_8;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_9;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_9: ;
        }
LE_8: ;
        tr->lab = -3;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 36 "door.atm"
        a_lin = 36;
        if ((st = a_index(&L[23], L[0], atm_K[6])) != A_OK) goto CL_1;
        a_lin = 36;
        if ((st = a_setindex(L[0], atm_K[2], L[23])) != A_OK) goto CL_1;
        a_clr(&L[23]);
        a_clr(&t->ret);
CL_1: A_UNUSED;
        a_depth = D + 0;
        if (st==A_GOTO && a_goto_is(0)) {
            st = A_OK;
            a_settop(base);
            switch (a_goto_land(t)) {
                case 1:
                    a_clrs(&L[2], 22);
                    goto AW_1;
                case 3:
                    a_clrs(&L[11], 13);
                    goto AW_3;
                case 5:
                    a_clrs(&L[15], 9);
                    goto AW_5;
            }
        }
LW_7: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 7;
            return A_AWAIT;
AW_7:
            base = a_top;
            a_lin = 36;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_7;
        }
        a_clrs(&L[1], 23);
        a_unname(&L[0], 1, D);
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
static const ALabelD atm_L1[3] = {
    { "opening", 0, 1, 0, -1, 0, 1, -1, -1, 1, 1 },
    { "waiting", 0, 3, 0, -1, 0, 1, -1, -1, 5, 1 },
    { "closing", 0, 5, 0, -1, 0, 1, -1, -1, 7, 1 },
};

static const AProto atm_P1 = { 24, 1, 0, 1, atm_P1_T, 3, atm_L1 };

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
    int n3 A_UNUSED = 0;
    int n4 A_UNUSED = 0;
    int n5 A_UNUSED = 0;
    int n6 A_UNUSED = 0;
    int n7 A_UNUSED = 0;
    int n8 A_UNUSED = 0;
    int n9 A_UNUSED = 0;
    int n10 A_UNUSED = 0;
    int n11 A_UNUSED = 0;
    int n12 A_UNUSED = 0;
    int n13 A_UNUSED = 0;
    int n14 A_UNUSED = 0;
    int n15 A_UNUSED = 0;
    int n16 A_UNUSED = 0;
    int n17 A_UNUSED = 0;
    int n18 A_UNUSED = 0;
    switch (tr->pc) {
        case 1: goto AW_1;
        case 2: goto AW_2;
        case 3: goto AW_3;
    }
    {
        a_depth = D + 0;
#line 10 "door.atm"
        a_lin = 10;
        a_pushc(a_int((AInt)8ULL));
        n0 = 1;
        {
            int b = a_top - n0;
            a_lin = 10;
            if ((st = a_call(atm_g_import, b)) != A_OK) goto CL_1;
            a_ret1(&L[1], b);
        }
        a_lin = 10;
        a_mov(&atm_G25_data, &L[1]);
        a_name(atm_G25_data, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 10 "door.atm"
        a_lin = 10;
        a_pushc(a_int((AInt)4ULL));
        n1 = 1;
        {
            int b = a_top - n1;
            a_lin = 10;
            if ((st = a_call(atm_g_import, b)) != A_OK) goto CL_1;
            a_ret1(&L[2], b);
        }
        a_lin = 10;
        a_mov(&atm_G26_io, &L[2]);
        a_name(atm_G26_io, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 10 "door.atm"
        a_lin = 10;
        a_pushc(a_int((AInt)6ULL));
        n2 = 1;
        {
            int b = a_top - n2;
            a_lin = 10;
            if ((st = a_call(atm_g_import, b)) != A_OK) goto CL_1;
            a_ret1(&L[3], b);
        }
        a_lin = 10;
        a_mov(&atm_G27_to, &L[3]);
        a_name(atm_G27_to, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 12 "door.atm"
        a_lin = 12;
        a_lin = 12;
        a_cpy(&atm_G28_FRACUNIT, a_int((AInt)65536ULL));
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 14 "door.atm"
        a_lin = 14;
        a_set(&L[4], a_task(&atm_P1, 0));
        a_lin = 14;
        a_name(L[4], 1);
        if ((st = a_chk_store(L[4], 1)) != A_OK) goto CL_1;
        a_mov(&atm_G24_Door, &L[4]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 39 "door.atm"
        a_lin = 39;
        a_set(&L[5], a_tab());
        n3 = a_args_unpack(L[0]);
        if ((st = a_tab_fill(L[5], 0, n3)) != A_OK) goto CL_1;
        a_lin = 39;
        a_mov(&atm_G30_args, &L[5]);
        a_name(atm_G30_args, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 40 "door.atm"
        a_lin = 40;
        if ((st = a_index(&L[6], atm_G30_args, a_int((AInt)0ULL))) != A_OK) goto CL_1;
        a_lin = 40;
        a_mov(&atm_G31_mode, &L[6]);
        a_name(atm_G31_mode, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 41 "door.atm"
        a_lin = 41;
        if ((st = a_index(&L[7], atm_G30_args, a_int((AInt)1ULL))) != A_OK) goto CL_1;
        a_lin = 41;
        a_mov(&atm_G32_arg2, &L[7]);
        a_name(atm_G32_arg2, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 42 "door.atm"
        a_lin = 42;
        if ((st = a_index(&L[8], atm_G30_args, a_int((AInt)2ULL))) != A_OK) goto CL_1;
        a_lin = 42;
        a_mov(&atm_G33_arg3, &L[8]);
        a_name(atm_G33_arg3, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 43 "door.atm"
        a_lin = 43;
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 44 "door.atm"
        a_lin = 44;
        a_set(&L[9], a_bool(a_is(atm_G31_mode, atm_K[7])));
        if (a_truthy(L[9])) {
            a_clr(&L[9]);
            {
                a_depth = D + 1;
#line 46 "door.atm"
                a_lin = 46;
                if ((st = a_index(&L[12], atm_G26_io, atm_K[8])) != A_OK) goto CL_2;
                a_pushc(atm_G32_arg2);
                n4 = 1;
                {
                    int b = a_top - n4;
                    a_lin = 46;
                    if ((st = a_call(L[12], b)) != A_OK) goto CL_2;
                    a_ret1(&L[11], b);
                }
                a_clr(&L[12]);
                a_lin = 46;
                a_mov(&L[10], &L[11]);
                a_name(L[10], D + 1);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_2;
#line 47 "door.atm"
                a_lin = 47;
                if ((st = a_index(&L[14], atm_G25_data, atm_K[9])) != A_OK) goto CL_2;
                if ((st = a_index(&L[15], atm_G26_io, atm_K[10])) != A_OK) goto CL_2;
                a_pushc(L[10]);
                a_pushc(atm_K[11]);
                n6 = 2;
                {
                    int b = a_top - n6;
                    a_lin = 47;
                    if ((st = a_call(L[15], b)) != A_OK) goto CL_2;
                    n5 = a_top - b;
                }
                a_clr(&L[15]);
                {
                    int b = a_top - n5;
                    a_lin = 47;
                    if ((st = a_call(L[14], b)) != A_OK) goto CL_2;
                    a_ret1(&L[13], b);
                }
                a_clr(&L[14]);
                a_lin = 47;
                a_name(L[13], 1);
                if ((st = a_chk_store(L[13], 1)) != A_OK) goto CL_2;
                a_mov(&atm_G34_save, &L[13]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_2;
#line 48 "door.atm"
                a_lin = 48;
                if ((st = a_index(&L[16], atm_G26_io, atm_K[12])) != A_OK) goto CL_2;
                a_pushc(L[10]);
                n7 = 1;
                {
                    int b = a_top - n7;
                    a_lin = 48;
                    if ((st = a_call(L[16], b)) != A_OK) goto CL_2;
                    a_settop(b);
                }
                a_clr(&L[16]);
CL_2: A_UNUSED;
                a_depth = D + 1;
                a_unname(&L[10], 1, D + 1);
                a_clrs(&L[10], 7);
                a_depth = D + 0;
                if (a_ndrop) st = a_drop_flush(st);
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
        } else {
            a_clr(&L[9]);
            if (a_truthy(a_bool(1))) {
                {
                    a_depth = D + 1;
#line 51 "door.atm"
                    a_lin = 51;
                    a_set(&L[17], a_tab());
                    a_born(L[17], atm_K[1]);
                    a_born(L[17], a_int((AInt)505ULL));
                    if ((st = a_setindex(L[17], atm_K[1], a_int((AInt)505ULL))) != A_OK) goto CL_3;
                    a_set(&L[18], a_tab());
                    a_set(&L[19], a_tab());
                    a_set(&L[20], a_tab());
                    if ((st = a_mul(&L[21], a_int((AInt)2ULL), atm_G28_FRACUNIT)) != A_OK) goto CL_3;
                    a_born(L[20], atm_K[3]);
                    a_born(L[20], L[21]);
                    if ((st = a_setindex(L[20], atm_K[3], L[21])) != A_OK) goto CL_3;
                    a_clr(&L[21]);
                    if ((st = a_mul(&L[22], a_int((AInt)68ULL), atm_G28_FRACUNIT)) != A_OK) goto CL_3;
                    a_born(L[20], atm_K[4]);
                    a_born(L[20], L[22]);
                    if ((st = a_setindex(L[20], atm_K[4], L[22])) != A_OK) goto CL_3;
                    a_clr(&L[22]);
                    a_born(L[20], atm_K[6]);
                    a_born(L[20], a_int((AInt)0ULL));
                    if ((st = a_setindex(L[20], atm_K[6], a_int((AInt)0ULL))) != A_OK) goto CL_3;
                    a_born(L[20], atm_K[2]);
                    a_born(L[20], a_int((AInt)0ULL));
                    if ((st = a_setindex(L[20], atm_K[2], a_int((AInt)0ULL))) != A_OK) goto CL_3;
                    if ((st = a_tag(L[20], atm_K[15])) != A_OK) goto CL_3;
                    a_born(L[19], atm_K[14]);
                    a_born(L[19], L[20]);
                    if ((st = a_setindex(L[19], atm_K[14], L[20])) != A_OK) goto CL_3;
                    a_clr(&L[20]);
                    a_born(L[18], a_int((AInt)4ULL));
                    a_born(L[18], L[19]);
                    if ((st = a_setindex(L[18], a_int((AInt)4ULL), L[19])) != A_OK) goto CL_3;
                    a_clr(&L[19]);
                    a_born(L[17], atm_K[13]);
                    a_born(L[17], L[18]);
                    if ((st = a_setindex(L[17], atm_K[13], L[18])) != A_OK) goto CL_3;
                    a_clr(&L[18]);
                    if ((st = a_tag(L[17], atm_K[16])) != A_OK) goto CL_3;
                    a_lin = 51;
                    a_name(L[17], 1);
                    if ((st = a_chk_store(L[17], 1)) != A_OK) goto CL_3;
                    a_mov(&atm_G34_save, &L[17]);
CL_3: A_UNUSED;
                    a_depth = D + 1;
                    a_clrs(&L[17], 6);
                    a_depth = D + 0;
                    if (a_ndrop) st = a_drop_flush(st);
                    if (st != A_OK) {
                        a_settop(base);
                        goto CL_1;
                    }
                }
            } else {
            }
        }
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 63 "door.atm"
        a_lin = 63;
        a_set(&L[24], a_bool(a_is(atm_G31_mode, atm_K[17])));
        a_mov(&L[23], &L[24]);
        if (a_truthy(L[23])) {
            if ((st = a_index(&L[26], atm_G27_to, atm_K[18])) != A_OK) goto CL_1;
            a_pushc(atm_G32_arg2);
            n8 = 1;
            {
                int b = a_top - n8;
                a_lin = 63;
                if ((st = a_call(L[26], b)) != A_OK) goto CL_1;
                a_ret1(&L[25], b);
            }
            a_clr(&L[26]);
            a_mov(&L[23], &L[25]);
        }
        a_lin = 63;
        a_mov(&atm_G36_stop, &L[23]);
        a_name(atm_G36_stop, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 64 "door.atm"
        a_lin = 64;
        a_cpy(&L[27], atm_G34_save);
        if ((st = a_index(&L[28], L[27], atm_K[13])) != A_OK) goto CL_1;
        a_clr(&L[27]);
        if ((st = a_index(&L[29], L[28], a_int((AInt)4ULL))) != A_OK) goto CL_1;
        a_clr(&L[28]);
        if ((st = a_index(&L[30], L[29], atm_K[14])) != A_OK) goto CL_1;
        a_clr(&L[29]);
        a_lin = 64;
        a_mov(&atm_G37_door, &L[30]);
        a_name(atm_G37_door, 1);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 65 "door.atm"
        a_lin = 65;
        a_pushc(atm_G37_door);
        n9 = 1;
        a_lin = 65;
        if ((st = a_spawn_pin(&L[32], atm_G24_Door, a_top-n9)) != A_OK) goto CL_1;
        a_mov(&L[31], &L[32]);
        a_lin = 65;
        a_mov(&atm_G38_t, &L[31]);
        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_1;
#line 66 "door.atm"
        a_lin = 66;
        while (1) {
            {
                a_depth = D + 1;
#line 67 "door.atm"
                a_lin = 67;
                if ((st = a_index(&L[34], atm_G25_data, atm_K[19])) != A_OK) goto CL_6;
                a_pushc(atm_G38_t);
                n10 = 1;
                {
                    int b = a_top - n10;
                    a_lin = 67;
                    if ((st = a_call(L[34], b)) != A_OK) goto CL_6;
                    a_ret1(&L[33], b);
                }
                a_clr(&L[34]);
                if ((st = a_eqop(&L[35], L[33], atm_K[20], 0)) != A_OK) goto CL_6;
                a_clr(&L[33]);
                n11 = 0;
                if (a_truthy(L[35])) {
                    a_pay_clear();
                    a_pay_addc(L[35]);
                    st = A_BREAK;
                    goto CL_6;
                }
                a_settop(a_top - n11);
                a_clr(&L[35]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_6;
#line 68 "door.atm"
                a_lin = 68;
                a_cpy(&L[36], atm_G34_save);
                a_cpy(&L[37], atm_G34_save);
                if ((st = a_index(&L[38], L[37], atm_K[1])) != A_OK) goto CL_6;
                a_clr(&L[37]);
                if ((st = a_add(&L[39], L[38], a_int((AInt)1ULL))) != A_OK) goto CL_6;
                a_clr(&L[38]);
                a_lin = 68;
                if ((st = a_setindex(L[36], atm_K[1], L[39])) != A_OK) goto CL_6;
                a_clr(&L[39]);
                a_clr(&L[36]);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_6;
#line 69 "door.atm"
                a_lin = 69;
                if ((st = a_index(&L[41], atm_G37_door, atm_K[2])) != A_OK) goto CL_6;
                a_lin = 69;
                a_mov(&L[40], &L[41]);
                a_name(L[40], D + 1);
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_6;
#line 70 "door.atm"
                a_lin = 70;
                a_lin = 70;
                if ((st = a_emit(a_int(0), atm_K[1])) != A_OK) goto CL_6;
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_6;
#line 71 "door.atm"
                a_lin = 71;
                if ((st = a_index(&L[42], atm_G37_door, atm_K[2])) != A_OK) goto CL_6;
                if ((st = a_eqop(&L[43], L[42], L[40], 1)) != A_OK) goto CL_6;
                a_clr(&L[42]);
                if (a_truthy(L[43])) {
                    a_clr(&L[43]);
                    {
                        a_depth = D + 2;
#line 72 "door.atm"
                        a_lin = 72;
                        a_cpy(&L[44], atm_G34_save);
                        if ((st = a_index(&L[45], L[44], atm_K[1])) != A_OK) goto CL_7;
                        a_clr(&L[44]);
                        if ((st = a_index(&L[46], atm_G37_door, atm_K[2])) != A_OK) goto CL_7;
                        a_pushm(&L[45]);
                        a_pushm(&L[46]);
                        n12 = 2;
                        {
                            int b = a_top - n12;
                            a_lin = 72;
                            if ((st = a_call(atm_g_print, b)) != A_OK) goto CL_7;
                            a_settop(b);
                        }
CL_7: A_UNUSED;
                        a_depth = D + 2;
                        a_clrs(&L[44], 3);
                        a_depth = D + 1;
                        if (a_ndrop) st = a_drop_flush(st);
                        if (st != A_OK) {
                            a_settop(base);
                            goto CL_6;
                        }
                    }
                } else {
                    a_clr(&L[43]);
                }
                if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_6;
#line 74 "door.atm"
                a_lin = 74;
                a_cpy(&L[47], atm_G34_save);
                if ((st = a_index(&L[48], L[47], atm_K[1])) != A_OK) goto CL_6;
                a_clr(&L[47]);
                if ((st = a_eqop(&L[49], L[48], atm_G36_stop, 0)) != A_OK) goto CL_6;
                a_clr(&L[48]);
                if (a_truthy(L[49])) {
                    a_clr(&L[49]);
                    {
                        a_depth = D + 2;
#line 75 "door.atm"
                        a_lin = 75;
                        if ((st = a_index(&L[51], atm_G25_data, atm_K[19])) != A_OK) goto CL_8;
                        a_pushc(atm_G38_t);
                        n13 = 1;
                        {
                            int b = a_top - n13;
                            a_lin = 75;
                            if ((st = a_call(L[51], b)) != A_OK) goto CL_8;
                            a_ret1(&L[50], b);
                        }
                        a_clr(&L[51]);
                        a_lin = 75;
                        if ((st = a_setindex(atm_G37_door, atm_K[0], L[50])) != A_OK) goto CL_8;
                        a_clr(&L[50]);
                        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_8;
#line 76 "door.atm"
                        a_lin = 76;
                        if ((st = a_index(&L[54], atm_G26_io, atm_K[8])) != A_OK) goto CL_8;
                        a_pushc(atm_G33_arg3);
                        a_pushc(atm_K[21]);
                        n14 = 2;
                        {
                            int b = a_top - n14;
                            a_lin = 76;
                            if ((st = a_call(L[54], b)) != A_OK) goto CL_8;
                            a_ret1(&L[53], b);
                        }
                        a_clr(&L[54]);
                        a_lin = 76;
                        a_mov(&L[52], &L[53]);
                        a_name(L[52], D + 2);
                        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_8;
#line 77 "door.atm"
                        a_lin = 77;
                        if ((st = a_index(&L[55], atm_G26_io, atm_K[22])) != A_OK) goto CL_8;
                        if ((st = a_index(&L[57], atm_G25_data, atm_K[23])) != A_OK) goto CL_8;
                        a_cpy(&L[58], atm_G34_save);
                        a_pushm(&L[58]);
                        n16 = 1;
                        {
                            int b = a_top - n16;
                            a_lin = 77;
                            if ((st = a_call(L[57], b)) != A_OK) goto CL_8;
                            a_ret1(&L[56], b);
                        }
                        a_clr(&L[57]);
                        a_pushc(L[52]);
                        a_pushm(&L[56]);
                        a_pushc(atm_K[24]);
                        n15 = 3;
                        {
                            int b = a_top - n15;
                            a_lin = 77;
                            if ((st = a_call(L[55], b)) != A_OK) goto CL_8;
                            a_settop(b);
                        }
                        a_clr(&L[55]);
                        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_8;
#line 78 "door.atm"
                        a_lin = 78;
                        if ((st = a_index(&L[59], atm_G26_io, atm_K[12])) != A_OK) goto CL_8;
                        a_pushc(L[52]);
                        n17 = 1;
                        {
                            int b = a_top - n17;
                            a_lin = 78;
                            if ((st = a_call(L[59], b)) != A_OK) goto CL_8;
                            a_settop(b);
                        }
                        a_clr(&L[59]);
                        if (a_ndrop && (st = a_drop_flush(A_OK)) != A_OK) goto CL_8;
#line 79 "door.atm"
                        a_lin = 79;
                        n18 = 0;
                        {
                            a_pay_pull(n18);
                            st = A_BREAK;
                            goto CL_8;
                        }
CL_8: A_UNUSED;
                        a_depth = D + 2;
                        a_unname(&L[52], 1, D + 2);
                        a_clrs(&L[50], 10);
                        a_depth = D + 1;
                        if (a_ndrop) st = a_drop_flush(st);
                        if (st != A_OK) {
                            a_settop(base);
                            goto CL_6;
                        }
                    }
                } else {
                    a_clr(&L[49]);
                }
CL_6: A_UNUSED;
                a_depth = D + 1;
                a_unname(&L[40], 1, D + 1);
                a_unname(&L[52], 1, D + 1);
                a_clrs(&L[33], 27);
                a_depth = D + 0;
                if (a_ndrop) st = a_drop_flush(st);
                if (st == A_BREAK) {
                    st = A_OK;
                    a_settop(base);
                    a_pay_clear();
                    goto LE_4;
                }
                if (st == A_SKIP) {
                    st = A_OK;
                    a_settop(base);
                    goto LE_5;
                }
                if (st != A_OK) {
                    a_settop(base);
                    goto CL_1;
                }
            }
LE_5: ;
        }
LE_4: ;
CL_1: A_UNUSED;
        a_depth = D + 0;
        st = a_blk_xfer(st, NULL, 0);
LW_1: ;
        if (a_conf_end(tr, &st, base)) {
            a_orph_doom(tr);
            a_pin_doom(&atm_G38_t);
            tr->pc = 1;
            return A_AWAIT;
AW_1:
            base = a_top;
            a_lin = 79;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_1;
        }
LW_2: ;
        if (a_pin_end(tr, &atm_G38_t, &st, base)) {
            a_orph_doom(tr);
            tr->pc = 2;
            return A_AWAIT;
AW_2:
            base = a_top;
            a_lin = 79;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_2;
        }
LW_3: ;
        if (a_orph_end(tr, &st, base)) {
            tr->pc = 3;
            return A_AWAIT;
AW_3:
            base = a_top;
            a_lin = 79;
            a_depth = D + 0;
            st = a_pin_resumed(tr);
            goto LW_3;
        }
        a_pin_clr(&atm_G38_t);
        a_unname(&L[10], 1, D + 0);
        a_unname(&L[40], 1, D + 0);
        a_unname(&L[52], 1, D + 0);
        a_clrs(&L[1], 59);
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
static const AProto atm_P0 = { 60, 0, 1, 1, atm_P0_T, 0, NULL };

AStatus atm_main (void) {
    atm_consts_init();
    return a_main(&atm_P0);
}

void atm_free (void) {
    a_clr(&atm_G38_t);
    a_clr(&atm_G37_door);
    a_clr(&atm_G36_stop);
    a_clr(&atm_G34_save);
    a_clr(&atm_G33_arg3);
    a_clr(&atm_G32_arg2);
    a_clr(&atm_G31_mode);
    a_clr(&atm_G30_args);
    a_clr(&atm_G28_FRACUNIT);
    a_clr(&atm_G27_to);
    a_clr(&atm_G26_io);
    a_clr(&atm_G25_data);
    a_clr(&atm_G24_Door);
    atm_env_quit();
    a_clrs(atm_K, 25);
}
