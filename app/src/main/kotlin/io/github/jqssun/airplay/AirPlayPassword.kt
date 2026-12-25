package io.github.jqssun.airplay

object AirPlayPassword {
    const val MIN_LENGTH = 4
    const val MAX_LENGTH = 63 // android_callback_ctx_t.password

    // plain ASCII only: senders disagree on how to encode anything else, so it might never match
    fun isValid(password: String) =
        password.length in MIN_LENGTH..MAX_LENGTH && password.all { it in ' '..'~' }
}
