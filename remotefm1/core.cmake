# SPDX-License-Identifier: GPL-3.0-only
# Lowrey FM (https://github.com/dialAdrone/Lowrey-FM-v-1.0) for remotefm1.com's native player: an FM1 Studio program
# (main.c on fm1.h, both at the repository's root), built as one unit with its own glue (core_lowrey.c: fm1.h on
# FM1VST's core ABI 6). Nothing is generated. The version is the release tag's (the workflow passes it).
fm1_add_core(lowrey ${CMAKE_CURRENT_LIST_DIR} SOURCE ${FM1WEB_TREE}
             UNIT core_lowrey.c DESC core_lowrey_desc.c
             FAMILY custom LICENSE GPL-3.0-only
             CREDITS "Lowrey FM by dialAdrone (GPL-3.0-only), an FM1 Studio program (FM1 Studio by Tim Samshuijzen). Its reverbs, echo and tape after FMEL-1 and Felucca (Leo Kuroshita, GPL-3.0). OMNI's harp, chord and bass after FoMni (Charles Vestal, GPL-3.0) and Chordian (Jan125, CC0). WAVES' wavetables from TastyWaves (marksweiss, GPL-3.0)."
             NO_GEN
             VERSION 1.2
             INCLUDES ${FM1WEB_TREE})
