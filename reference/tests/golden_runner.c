/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */
#include "golden_runner.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const gv_value_t *find_arg(const gv_vector_t *v, const char *key) {
    size_t i;
    for (i = 0; i < v->nargs; i++) {
        if (strcmp(v->args[i].key, key) == 0) {
            return &v->args[i].v;
        }
    }
    return NULL;
}

bool gv_has_arg(const gv_vector_t *v, const char *key) {
    return find_arg(v, key) != NULL;
}

int gv_arg_int(const gv_vector_t *v, const char *key, long long *out) {
    const gv_value_t *a = find_arg(v, key);
    if (a == NULL || a->kind != GV_INT) {
        return -1;
    }
    *out = a->i;
    return 0;
}

int gv_arg_str(const gv_vector_t *v, const char *key, const char **out) {
    const gv_value_t *a = find_arg(v, key);
    if (a == NULL || a->kind != GV_STR) {
        return -1;
    }
    *out = a->s;
    return 0;
}

int gv_arg_list(const gv_vector_t *v, const char *key, const long long **out, size_t *n) {
    const gv_value_t *a = find_arg(v, key);
    if (a == NULL || a->kind != GV_LIST) {
        return -1;
    }
    *out = a->list;
    *n = a->n;
    return 0;
}

void gv_out_list(mock_t *m, const long long *vals, size_t n) {
    size_t i;
    for (i = 0; i < n && i < sizeof m->out_list / sizeof m->out_list[0]; i++) {
        m->out_list[i] = vals[i];
    }
    m->out_n = i;
}

void gv_out_key(mock_t *m, const char *key, long long val) {
    if (m->out_nkeys < sizeof m->out_key / sizeof m->out_key[0]) {
        m->out_key[m->out_nkeys] = key;
        m->out_val[m->out_nkeys] = val;
        m->out_nkeys++;
    }
}

/* Compare list / map results published by the dispatcher. */
static bool compare_structured(const gv_vector_t *v, const mock_t *m, char *msg, size_t msgsz) {
    size_t i, j;
    if (v->result.kind == GV_LIST) {
        if (m->out_n != v->result.n) {
            snprintf(msg, msgsz, "result list length %zu, expected %zu", m->out_n, v->result.n);
            return false;
        }
        for (i = 0; i < v->result.n; i++) {
            if (m->out_list[i] != v->result.list[i]) {
                snprintf(msg, msgsz, "result[%zu] = %lld, expected %lld", i, m->out_list[i],
                         v->result.list[i]);
                return false;
            }
        }
    } else if (v->result.kind == GV_MAP) {
        for (i = 0; i < v->result.nmap; i++) {
            const gv_kv_t *e = &v->result.map[i];
            bool found = false;
            for (j = 0; j < m->out_nkeys; j++) {
                if (strcmp(m->out_key[j], e->key) == 0) {
                    found = true;
                    if (e->v.kind == GV_INT && m->out_val[j] != e->v.i) {
                        snprintf(msg, msgsz, "result.%s = %lld, expected %lld", e->key,
                                 m->out_val[j], e->v.i);
                        return false;
                    }
                    if (e->v.kind == GV_NONE) {
                        snprintf(msg, msgsz, "result.%s set (%lld), expected none", e->key,
                                 m->out_val[j]);
                        return false;
                    }
                }
            }
            if (!found && e->v.kind != GV_NONE) {
                snprintf(msg, msgsz, "result.%s missing, expected %lld", e->key, e->v.i);
                return false;
            }
        }
    }
    return true;
}

#define MAX_CMP 512

static const char *find_divergence(const char *name, const gv_divergence_t *d, size_t nd) {
    size_t i;
    for (i = 0; i < nd; i++) {
        if (strcmp(d[i].name, name) == 0) {
            return d[i].reason;
        }
    }
    return NULL;
}

/* Returns true if the write log matches the expectation; msg gets the first difference. */
static bool compare_writes(const gv_vector_t *v, const mock_t *m, char *msg, size_t msgsz) {
    size_t i, j;
    unsigned char used[MAX_CMP];

    if (v->nwrites > MAX_CMP) {
        snprintf(msg, msgsz, "vector has too many writes (%zu)", v->nwrites);
        return false;
    }
    if (m->nwrites != v->nwrites) {
        snprintf(msg, msgsz, "write count %zu, expected %zu", m->nwrites, v->nwrites);
        return false;
    }
    if (v->order_matters) {
        for (i = 0; i < v->nwrites; i++) {
            if (m->wlog[i].reg != v->writes[i].reg || m->wlog[i].val != v->writes[i].val) {
                snprintf(msg, msgsz, "write #%zu: got 0x%02X=0x%04X, expected 0x%02X=0x%04X", i,
                         m->wlog[i].reg, m->wlog[i].val, v->writes[i].reg, v->writes[i].val);
                return false;
            }
        }
        return true;
    }
    memset(used, 0, sizeof used);
    for (i = 0; i < v->nwrites; i++) {
        bool found = false;
        for (j = 0; j < m->nwrites && !found; j++) {
            if (!used[j] && m->wlog[j].reg == v->writes[i].reg &&
                m->wlog[j].val == v->writes[i].val) {
                used[j] = 1;
                found = true;
            }
        }
        if (!found) {
            snprintf(msg, msgsz, "missing write 0x%02X=0x%04X (unordered compare)",
                     v->writes[i].reg, v->writes[i].val);
            return false;
        }
    }
    return true;
}

int gv_run_suite(const char *suite, const gv_vector_t *vs, size_t n, gv_dispatch_fn dispatch,
                 const gv_divergence_t *div, size_t ndiv) {
    mock_t *m = (mock_t *)malloc(sizeof *m);
    size_t i, k;
    unsigned npass = 0, ndiv_n = 0, npend = 0, nfail = 0;
    const char *strict = getenv("GV_STRICT");

    if (m == NULL) {
        return 1;
    }
    for (i = 0; i < n; i++) {
        const gv_vector_t *v = &vs[i];
        const char *reason = find_divergence(v->name, div, ndiv);
        char msg[160] = "";
        int rc;
        bool ok = true;

        if (reason != NULL) {
            printf("  DIVERGED %s (%s): %s\n", v->name, v->op, reason);
            ndiv_n++;
            continue;
        }
        mock_init_xfer(m);
        for (k = 0; k < v->nreads; k++) {
            mock_script_read(m, v->reads[k].reg, v->reads[k].val);
        }
        rc = dispatch(v, m);
        if (rc == GV_RC_NOT_WIRED) {
            npend++;
            continue;
        }
        if (rc == GV_RC_UNKNOWN_OP) {
            snprintf(msg, sizeof msg, "unknown op '%s'", v->op);
            ok = false;
        } else if (rc == GV_RC_BAD_ARGS) {
            snprintf(msg, sizeof msg, "bad/missing args for op '%s'", v->op);
            ok = false;
        } else if (!compare_writes(v, m, msg, sizeof msg)) {
            ok = false;
        } else if (v->result.kind == GV_INT && (long long)rc != v->result.i) {
            snprintf(msg, sizeof msg, "result %d, expected %lld", rc, v->result.i);
            ok = false;
        } else if (!compare_structured(v, m, msg, sizeof msg)) {
            ok = false;
        } else if (m->violations != 0u) {
            snprintf(msg, sizeof msg, "mock violation: %s", m->viol_msg[0]);
            ok = false;
        }
        if (ok) {
            npass++;
        } else {
            nfail++;
            printf("  FAIL %s (%s) [%s]: %s\n", v->name, v->op, v->where, msg);
            if (getenv("GV_VERBOSE") != NULL) {
                printf("    got:");
                for (k = 0; k < m->nwrites && k < MOCK_LOG_MAX; k++) {
                    printf(" %02X=%04X", m->wlog[k].reg, m->wlog[k].val);
                }
                printf("\n    exp:");
                for (k = 0; k < v->nwrites; k++) {
                    printf(" %02X=%04X", v->writes[k].reg, v->writes[k].val);
                }
                printf("\n");
            }
        }
    }
    printf("%s: %zu vectors: %u pass, %u diverged, %u pending, %u FAIL\n", suite, n, npass, ndiv_n,
           npend, nfail);
    free(m);
    if (strict != NULL && strict[0] != '\0' && strict[0] != '0') {
        nfail += npend;
    }
    return (int)nfail;
}
