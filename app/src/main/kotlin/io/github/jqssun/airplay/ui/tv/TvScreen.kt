package io.github.jqssun.airplay.ui.tv

/** What the TV shows; derived from service state, never stored. */
sealed interface TvScreen {
    data object FirstRun : TvScreen
    data class Idle(val connecting: Boolean) : TvScreen
    data object Mirroring : TvScreen
    data object Video : TvScreen
    data object Audio : TvScreen
}

data class TvSession(
    val firstRunDone: Boolean,
    val connectionCount: Int,
    val mirroringActive: Boolean,
    val audioOnly: Boolean,
    val videoPlaybackActive: Boolean,
    val videoSessionPending: Boolean,
)

fun resolveTvScreen(s: TvSession): TvScreen = when {
    s.videoPlaybackActive || s.videoSessionPending -> TvScreen.Video
    s.mirroringActive && !s.audioOnly -> TvScreen.Mirroring
    s.audioOnly && s.connectionCount > 0 -> TvScreen.Audio
    !s.firstRunDone -> TvScreen.FirstRun
    else -> TvScreen.Idle(connecting = s.connectionCount > 0)
}
