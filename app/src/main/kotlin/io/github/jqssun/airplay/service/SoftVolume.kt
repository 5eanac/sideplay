package io.github.jqssun.airplay.service

import kotlin.math.pow

/** Sender volume applied in-app, for devices whose system volume cannot be changed. */
object SoftVolume {
    /** AirPlay volume in dB (0 = full, -30 = bottom of the slider, -144 = mute) to a linear gain. */
    fun gain(db: Float): Float = if (db <= -30f) 0f else 10f.pow(db / 20f).coerceAtMost(1f)
}
