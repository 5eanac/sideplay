package io.github.jqssun.airplay

import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test

class AirPlayPasswordTest {
    @Test fun acceptsUsualPasswords() {
        listOf("1234", "correct horse", "p@ss:\"word\"", "x".repeat(63)).forEach { assertTrue(it, AirPlayPassword.isValid(it)) }
    }

    @Test fun rejectsTooShortOrTooLong() {
        listOf("", "123", "x".repeat(64)).forEach { assertFalse(it, AirPlayPassword.isValid(it)) }
    }

    @Test fun rejectsWhatSendersMayEncodeDifferently() {
        listOf("grün1234", "pass\n1234", "\uD83D\uDE00abcd").forEach { assertFalse(it, AirPlayPassword.isValid(it)) }
    }
}
