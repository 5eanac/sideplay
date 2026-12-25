#ifndef ACCESS_PASSWORD_H
#define ACCESS_PASSWORD_H

/* RFC 2617 Digest check of the AirPlay password. used by UxPlay patch 0012 */

typedef enum {
    ACCESS_PASSWORD_OK,
    ACCESS_PASSWORD_STALE,  /* right password, but answered to a nonce that is no longer valid */
    ACCESS_PASSWORD_BAD
} access_password_t;

access_password_t access_password_check(const char *method, const char *authorization,
                                        const char *nonce, const char *password);

#endif  // ACCESS_PASSWORD_H
