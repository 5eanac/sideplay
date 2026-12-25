package io.github.jqssun.airplay.service

import org.junit.Assert.assertEquals
import org.junit.Test

class SoftVolumeTest {
    @Test fun fullVolumeIsUnityGain() = assertEquals(1f, SoftVolume.gain(0f), 0f)

    @Test fun muteIsSilent() = assertEquals(0f, SoftVolume.gain(-144f), 0f)

    @Test fun bottomOfTheSliderIsSilent() = assertEquals(0f, SoftVolume.gain(-30f), 0f)

    @Test fun decibelsBecomeLinearGain() = assertEquals(0.1f, SoftVolume.gain(-20f), 0.0001f)

    @Test fun neverAmplifies() = assertEquals(1f, SoftVolume.gain(6f), 0f)
}
