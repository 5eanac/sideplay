#include "access_password.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "crypto.h"

#define FIELD_LEN 256
#define URI_LEN 1025  /* raop.c rejects longer header values */
#define HASH_LEN 33

/* copy the value of one Digest parameter; false if absent, malformed or too long */
static bool _param(const char *authorization, const char *name, char *out, size_t size) {
    const size_t name_len = strlen(name);
    const char *p = authorization;
    for (;;) {
        while (*p == ' ' || *p == ',') p++;
        const char *key = p;
        while (*p && *p != '=' && *p != ',' && *p != ' ') p++;
        const size_t key_len = (size_t) (p - key);
        if (*p != '=') return false;
        p++;
        const char *value = p;
        size_t value_len;
        if (*p == '"') {
            value++;
            const char *end = strchr(value, '"');
            if (!end) return false;
            value_len = (size_t) (end - value);
            p = end + 1;
        } else {
            while (*p && *p != ',' && *p != ' ') p++;
            value_len = (size_t) (p - value);
        }
        if (key_len == name_len && !strncasecmp(key, name, name_len)) {
            if (value_len >= size) return false;
            memcpy(out, value, value_len);
            out[value_len] = '\0';
            return true;
        }
    }
}

static bool _md5(char *text, bool upper, char out[HASH_LEN]) {
    char *hash = get_md5(text);
    if (!hash) return false;
    snprintf(out, HASH_LEN, "%s", hash);
    free(hash);
    if (upper) {
        for (char *c = out; *c; c++) *c = (char) toupper((unsigned char) *c);
    }
    return true;
}

static bool _same_hash(const char *a, const char *b) {
    if (strlen(a) != HASH_LEN - 1 || strlen(b) != HASH_LEN - 1) return false;
    int diff = 0;
    for (int i = 0; i < HASH_LEN - 1; i++) {
        diff |= tolower((unsigned char) a[i]) ^ tolower((unsigned char) b[i]);
    }
    return diff == 0;
}

access_password_t access_password_check(const char *method, const char *authorization,
                                        const char *nonce, const char *password) {
    char user[FIELD_LEN], realm[FIELD_LEN], client_nonce[FIELD_LEN], response[FIELD_LEN];
    char qop[FIELD_LEN], nc[FIELD_LEN], cnonce[FIELD_LEN], algorithm[FIELD_LEN];
    char uri[URI_LEN];
    char text[2 * URI_LEN];
    char ha1[HASH_LEN], ha2[HASH_LEN], want[HASH_LEN];

    if (!method || !authorization || !password || !*password) return ACCESS_PASSWORD_BAD;
    if (strncasecmp(authorization, "Digest ", 7)) return ACCESS_PASSWORD_BAD;
    authorization += 7;
    if (!_param(authorization, "username", user, sizeof(user)) ||
        !_param(authorization, "realm", realm, sizeof(realm)) ||
        !_param(authorization, "nonce", client_nonce, sizeof(client_nonce)) ||
        !_param(authorization, "uri", uri, sizeof(uri)) ||
        !_param(authorization, "response", response, sizeof(response))) {
        return ACCESS_PASSWORD_BAD;
    }
    if (_param(authorization, "algorithm", algorithm, sizeof(algorithm)) && strcasecmp(algorithm, "MD5")) {
        return ACCESS_PASSWORD_BAD;
    }
    const bool with_qop = _param(authorization, "qop", qop, sizeof(qop));
    if (with_qop && (strcmp(qop, "auth") || !_param(authorization, "nc", nc, sizeof(nc)) ||
                     !_param(authorization, "cnonce", cnonce, sizeof(cnonce)))) {
        return ACCESS_PASSWORD_BAD;
    }

    /* the RFC hashes lowercase hex; some classic AirPlay senders hash uppercase hex instead */
    bool match = false;
    for (int upper = 0; upper < 2 && !match; upper++) {
        snprintf(text, sizeof(text), "%s:%s:%s", user, realm, password);
        if (!_md5(text, upper, ha1)) return ACCESS_PASSWORD_BAD;
        snprintf(text, sizeof(text), "%s:%s", method, uri);
        if (!_md5(text, upper, ha2)) return ACCESS_PASSWORD_BAD;
        if (with_qop) {
            snprintf(text, sizeof(text), "%s:%s:%s:%s:%s:%s", ha1, client_nonce, nc, cnonce, qop, ha2);
        } else {
            snprintf(text, sizeof(text), "%s:%s:%s", ha1, client_nonce, ha2);
        }
        if (!_md5(text, upper, want)) return ACCESS_PASSWORD_BAD;
        match = _same_hash(want, response);
    }
    if (!match) return ACCESS_PASSWORD_BAD;
    return nonce && !strcmp(client_nonce, nonce) ? ACCESS_PASSWORD_OK : ACCESS_PASSWORD_STALE;
}
