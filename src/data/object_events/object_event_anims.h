static const union AnimCmd sAnim_RedFaceSouth[] = {
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedFaceNorth[] = {
    ANIMCMD_FRAME(1, 16),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedFaceWest[] = {
    ANIMCMD_FRAME(2, 16),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedFaceEast[] = {
    ANIMCMD_FRAME(2, 16, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoSouth[] = {
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoNorth[] = {
    ANIMCMD_FRAME(5, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(6, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoWest[] = {
    ANIMCMD_FRAME(7, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(8, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoEast[] = {
    ANIMCMD_FRAME(7, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(8, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 8, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFastSouth[] = {
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFastNorth[] = {
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFastWest[] = {
    ANIMCMD_FRAME(7, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFastEast[] = {
    ANIMCMD_FRAME(7, 4, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 4, .hFlip = TRUE),
    ANIMCMD_FRAME(8, 4, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 4, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFasterSouth[] = {
    ANIMCMD_FRAME(3, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(4, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFasterNorth[] = {
    ANIMCMD_FRAME(5, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(6, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFasterWest[] = {
    ANIMCMD_FRAME(7, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(8, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFasterEast[] = {
    ANIMCMD_FRAME(7, 2, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 2, .hFlip = TRUE),
    ANIMCMD_FRAME(8, 2, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 2, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFastestSouth[] = {
    ANIMCMD_FRAME(3, 1),
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_FRAME(4, 1),
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFastestNorth[] = {
    ANIMCMD_FRAME(5, 1),
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_FRAME(6, 1),
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFastestWest[] = {
    ANIMCMD_FRAME(7, 1),
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_FRAME(8, 1),
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGoFastestEast[] = {
    ANIMCMD_FRAME(7, 1, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 1, .hFlip = TRUE),
    ANIMCMD_FRAME(8, 1, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 1, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedFieldMove[] = {
    ANIMCMD_FRAME(18, 4),
    ANIMCMD_FRAME(19, 4),
    ANIMCMD_FRAME(20, 4),
    ANIMCMD_FRAME(21, 4),
    ANIMCMD_FRAME(22, 8),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedVSSeeker[] = {
    ANIMCMD_FRAME(18, 4),
    ANIMCMD_FRAME(19, 4),
    ANIMCMD_FRAME(23, 4),
    ANIMCMD_FRAME(24, 4),
    ANIMCMD_LOOP(0),
    ANIMCMD_FRAME(25, 4),
    ANIMCMD_FRAME(26, 4),
    ANIMCMD_LOOP(6),
    ANIMCMD_FRAME(24, 4),
    ANIMCMD_FRAME(19, 4),
    ANIMCMD_FRAME(18, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedRunSouth[] = {
    ANIMCMD_FRAME(9, 5),
    ANIMCMD_FRAME(10, 3),
    ANIMCMD_FRAME(9, 5),
    ANIMCMD_FRAME(11, 3),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedRunNorth[] = {
    ANIMCMD_FRAME(12, 5),
    ANIMCMD_FRAME(13, 3),
    ANIMCMD_FRAME(12, 5),
    ANIMCMD_FRAME(14, 3),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedRunWest[] = {
    ANIMCMD_FRAME(15, 5),
    ANIMCMD_FRAME(16, 3),
    ANIMCMD_FRAME(15, 5),
    ANIMCMD_FRAME(17, 3),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedRunEast[] = {
    ANIMCMD_FRAME(15, 5, .hFlip = TRUE),
    ANIMCMD_FRAME(16, 3, .hFlip = TRUE),
    ANIMCMD_FRAME(15, 5, .hFlip = TRUE),
    ANIMCMD_FRAME(17, 3, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedSpinSouth[] = {
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(2, 2, .hFlip = TRUE),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedSpinNorth[] = {
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(2, 2, .hFlip = TRUE),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedSpinWest[] = {
    ANIMCMD_FRAME(2, 2, .hFlip = TRUE), // Starts by facing East?
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedSpinEast[] = {
    ANIMCMD_FRAME(2, 2), // Starts by facing West?
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(2, 2, .hFlip = TRUE),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedShakeHeadOrWalkInPlace[] = {
    ANIMCMD_FRAME(18, 16),
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_FRAME(19, 16),
    ANIMCMD_FRAME(0, 32),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_RedNormal[] = {
    [ANIM_STD_FACE_SOUTH]              = sAnim_RedFaceSouth,
    [ANIM_STD_FACE_NORTH]              = sAnim_RedFaceNorth,
    [ANIM_STD_FACE_WEST]               = sAnim_RedFaceWest,
    [ANIM_STD_FACE_EAST]               = sAnim_RedFaceEast,
    [ANIM_STD_GO_SOUTH]                = sAnim_RedGoSouth,
    [ANIM_STD_GO_NORTH]                = sAnim_RedGoNorth,
    [ANIM_STD_GO_WEST]                 = sAnim_RedGoWest,
    [ANIM_STD_GO_EAST]                 = sAnim_RedGoEast,
    [ANIM_STD_GO_FAST_SOUTH]           = sAnim_RedGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]           = sAnim_RedGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]            = sAnim_RedGoFastWest,
    [ANIM_STD_GO_FAST_EAST]            = sAnim_RedGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]         = sAnim_RedGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]         = sAnim_RedGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]          = sAnim_RedGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]          = sAnim_RedGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH]        = sAnim_RedGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH]        = sAnim_RedGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]         = sAnim_RedGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]         = sAnim_RedGoFastestEast,
    [ANIM_FIELD_MOVE]                  = sAnim_RedFieldMove,
    [ANIM_VS_SEEKER]                   = sAnim_RedVSSeeker,
    [ANIM_RUN_SOUTH]                   = sAnim_RedRunSouth,
    [ANIM_RUN_NORTH]                   = sAnim_RedRunNorth,
    [ANIM_RUN_WEST]                    = sAnim_RedRunWest,
    [ANIM_RUN_EAST]                    = sAnim_RedRunEast,
    [ANIM_SPIN_SOUTH]                  = sAnim_RedSpinSouth,
    [ANIM_SPIN_NORTH]                  = sAnim_RedSpinNorth,
    [ANIM_SPIN_WEST]                   = sAnim_RedSpinWest,
    [ANIM_SPIN_EAST]                   = sAnim_RedSpinEast,
    [ANIM_SHAKE_HEAD_OR_WALK_IN_PLACE] = sAnim_RedShakeHeadOrWalkInPlace,
};

static const union AnimCmd sAnim_GreenFaceSouth[] = {
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenFaceNorth[] = {
    ANIMCMD_FRAME(1, 16),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenFaceWest[] = {
    ANIMCMD_FRAME(2, 16),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenFaceEast[] = {
    ANIMCMD_FRAME(3, 16),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoSouth[] = {
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(5, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoNorth[] = {
    ANIMCMD_FRAME(6, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(7, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoWest[] = {
    ANIMCMD_FRAME(8, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(9, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoEast[] = {
    ANIMCMD_FRAME(10, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(11, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFastSouth[] = {
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFastNorth[] = {
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(7, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFastWest[] = {
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(9, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFastEast[] = {
    ANIMCMD_FRAME(10, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(11, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFasterSouth[] = {
    ANIMCMD_FRAME(4, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(5, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFasterNorth[] = {
    ANIMCMD_FRAME(6, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(7, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFasterWest[] = {
    ANIMCMD_FRAME(8, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(9, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFasterEast[] = {
    ANIMCMD_FRAME(10, 2),
    ANIMCMD_FRAME(3, 2),
    ANIMCMD_FRAME(11, 2),
    ANIMCMD_FRAME(3, 2),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFastestSouth[] = {
    ANIMCMD_FRAME(4, 1),
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_FRAME(5, 1),
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFastestNorth[] = {
    ANIMCMD_FRAME(6, 1),
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_FRAME(7, 1),
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFastestWest[] = {
    ANIMCMD_FRAME(8, 1),
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_FRAME(9, 1),
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGoFastestEast[] = {
    ANIMCMD_FRAME(10, 1),
    ANIMCMD_FRAME(3, 1),
    ANIMCMD_FRAME(11, 1),
    ANIMCMD_FRAME(3, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenFieldMove[] = {
    ANIMCMD_FRAME(27, 4),
    ANIMCMD_FRAME(28, 4),
    ANIMCMD_FRAME(29, 4),
    ANIMCMD_FRAME(30, 4),
    ANIMCMD_FRAME(31, 8),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_GreenVSSeeker[] = {
    ANIMCMD_FRAME(27, 4),
    ANIMCMD_FRAME(28, 4),
    ANIMCMD_FRAME(32, 4),
    ANIMCMD_FRAME(33, 4),
    ANIMCMD_LOOP(0),
    ANIMCMD_FRAME(34, 4),
    ANIMCMD_FRAME(35, 4),
    ANIMCMD_LOOP(6),
    ANIMCMD_FRAME(33, 4),
    ANIMCMD_FRAME(28, 4),
    ANIMCMD_FRAME(27, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_GreenRunSouth[] = {
    ANIMCMD_FRAME(12, 5),
    ANIMCMD_FRAME(13, 3),
    ANIMCMD_FRAME(12, 5),
    ANIMCMD_FRAME(14, 3),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenRunNorth[] = {
    ANIMCMD_FRAME(15, 5),
    ANIMCMD_FRAME(16, 3),
    ANIMCMD_FRAME(15, 5),
    ANIMCMD_FRAME(17, 3),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenRunWest[] = {
    ANIMCMD_FRAME(18, 5),
    ANIMCMD_FRAME(19, 3),
    ANIMCMD_FRAME(18, 5),
    ANIMCMD_FRAME(20, 3),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenRunEast[] = {
    ANIMCMD_FRAME(21, 5),
    ANIMCMD_FRAME(22, 3),
    ANIMCMD_FRAME(21, 5),
    ANIMCMD_FRAME(23, 3),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenSpinSouth[] = {
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(3, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_GreenSpinNorth[] = {
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(3, 2),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_GreenSpinWest[] = {
    ANIMCMD_FRAME(3, 2), // Starts by facing East?
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_GreenSpinEast[] = {
    ANIMCMD_FRAME(2, 2), // Starts by facing West?
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(3, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_GreenShakeHeadOrWalkInPlace[] = {
    ANIMCMD_FRAME(36, 16),
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_FRAME(37, 16),
    ANIMCMD_FRAME(0, 32),
    ANIMCMD_LOOP(1),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_GreenNormal[] = {
    [ANIM_STD_FACE_SOUTH]              = sAnim_GreenFaceSouth,
    [ANIM_STD_FACE_NORTH]              = sAnim_GreenFaceNorth,
    [ANIM_STD_FACE_WEST]               = sAnim_GreenFaceWest,
    [ANIM_STD_FACE_EAST]               = sAnim_GreenFaceEast,
    [ANIM_STD_GO_SOUTH]                = sAnim_GreenGoSouth,
    [ANIM_STD_GO_NORTH]                = sAnim_GreenGoNorth,
    [ANIM_STD_GO_WEST]                 = sAnim_GreenGoWest,
    [ANIM_STD_GO_EAST]                 = sAnim_GreenGoEast,
    [ANIM_STD_GO_FAST_SOUTH]           = sAnim_GreenGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]           = sAnim_GreenGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]            = sAnim_GreenGoFastWest,
    [ANIM_STD_GO_FAST_EAST]            = sAnim_GreenGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]         = sAnim_GreenGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]         = sAnim_GreenGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]          = sAnim_GreenGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]          = sAnim_GreenGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH]        = sAnim_GreenGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH]        = sAnim_GreenGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]         = sAnim_GreenGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]         = sAnim_GreenGoFastestEast,
    [ANIM_FIELD_MOVE]                  = sAnim_GreenFieldMove,
    [ANIM_VS_SEEKER]                   = sAnim_GreenVSSeeker,
    [ANIM_RUN_SOUTH]                   = sAnim_GreenRunSouth,
    [ANIM_RUN_NORTH]                   = sAnim_GreenRunNorth,
    [ANIM_RUN_WEST]                    = sAnim_GreenRunWest,
    [ANIM_RUN_EAST]                    = sAnim_GreenRunEast,
    [ANIM_SPIN_SOUTH]                  = sAnim_GreenSpinSouth,
    [ANIM_SPIN_NORTH]                  = sAnim_GreenSpinNorth,
    [ANIM_SPIN_WEST]                   = sAnim_GreenSpinWest,
    [ANIM_SPIN_EAST]                   = sAnim_GreenSpinEast,
    [ANIM_SHAKE_HEAD_OR_WALK_IN_PLACE] = sAnim_GreenShakeHeadOrWalkInPlace,
};

static const union AnimCmd sAnim_RedBikeFieldMove[] = {
    ANIMCMD_FRAME(9, 4),
    ANIMCMD_FRAME(10, 4),
    ANIMCMD_FRAME(11, 4),
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(13, 8),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedBikeVSSeeker[] = {
    ANIMCMD_FRAME(9, 4),
    ANIMCMD_FRAME(10, 4),
    ANIMCMD_FRAME(14, 4),
    ANIMCMD_FRAME(15, 4),
    ANIMCMD_LOOP(0),
    ANIMCMD_FRAME(16, 4),
    ANIMCMD_FRAME(17, 4),
    ANIMCMD_LOOP(6),
    ANIMCMD_FRAME(15, 4),
    ANIMCMD_FRAME(10, 4),
    ANIMCMD_FRAME(9, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_RedBike[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_RedFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_RedFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_RedFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_RedFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_RedGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_RedGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_RedGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_RedGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_RedGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_RedGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_RedGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_RedGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_RedGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_RedGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_RedGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_RedGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_RedGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_RedGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_RedGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_RedGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_RedBikeFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_RedBikeVSSeeker,
};

static const union AnimCmd sAnim_GreenBikeFieldMove[] = {
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(13, 4),
    ANIMCMD_FRAME(14, 4),
    ANIMCMD_FRAME(15, 4),
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_GreenBikeVSSeeker[] = {
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(13, 4),
    ANIMCMD_FRAME(17, 4),
    ANIMCMD_FRAME(18, 4),
    ANIMCMD_LOOP(0),
    ANIMCMD_FRAME(19, 4),
    ANIMCMD_FRAME(20, 4),
    ANIMCMD_LOOP(6),
    ANIMCMD_FRAME(18, 4),
    ANIMCMD_FRAME(13, 4),
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_GreenBike[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_GreenFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_GreenFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_GreenFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_GreenFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_GreenGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_GreenGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_GreenGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_GreenGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_GreenGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_GreenGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_GreenGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_GreenGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_GreenGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_GreenGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_GreenGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_GreenGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_GreenGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_GreenGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_GreenGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_GreenGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_GreenBikeFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_GreenBikeVSSeeker,
};

static const union AnimCmd sAnim_RedSurfFaceSouth[] = {
    ANIMCMD_FRAME(29, 60),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedSurfFaceNorth[] = {
    ANIMCMD_FRAME(30, 60),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedSurfFaceWest[] = {
    ANIMCMD_FRAME(31, 60),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedSurfFaceEast[] = {
    ANIMCMD_FRAME(31, 60, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGetOnOffSurfSouth[] = {
    ANIMCMD_FRAME(29, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGetOnOffSurfNorth[] = {
    ANIMCMD_FRAME(30, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGetOnOffSurfWest[] = {
    ANIMCMD_FRAME(31, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedGetOnOffSurfEast[] = {
    ANIMCMD_FRAME(31, 32, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_RedSurf[] = {
    [ANIM_STD_FACE_SOUTH]           = sAnim_RedSurfFaceSouth,
    [ANIM_STD_FACE_NORTH]           = sAnim_RedSurfFaceNorth,
    [ANIM_STD_FACE_WEST]            = sAnim_RedSurfFaceWest,
    [ANIM_STD_FACE_EAST]            = sAnim_RedSurfFaceEast,
    [ANIM_STD_GO_SOUTH]             = sAnim_RedSurfFaceSouth,
    [ANIM_STD_GO_NORTH]             = sAnim_RedSurfFaceNorth,
    [ANIM_STD_GO_WEST]              = sAnim_RedSurfFaceWest,
    [ANIM_STD_GO_EAST]              = sAnim_RedSurfFaceEast,
    [ANIM_STD_GO_FAST_SOUTH]        = sAnim_RedSurfFaceSouth,
    [ANIM_STD_GO_FAST_NORTH]        = sAnim_RedSurfFaceNorth,
    [ANIM_STD_GO_FAST_WEST]         = sAnim_RedSurfFaceWest,
    [ANIM_STD_GO_FAST_EAST]         = sAnim_RedSurfFaceEast,
    [ANIM_STD_GO_FASTER_SOUTH]      = sAnim_RedSurfFaceSouth,
    [ANIM_STD_GO_FASTER_NORTH]      = sAnim_RedSurfFaceNorth,
    [ANIM_STD_GO_FASTER_WEST]       = sAnim_RedSurfFaceWest,
    [ANIM_STD_GO_FASTER_EAST]       = sAnim_RedSurfFaceEast,
    [ANIM_STD_GO_FASTEST_SOUTH]     = sAnim_RedSurfFaceSouth,
    [ANIM_STD_GO_FASTEST_NORTH]     = sAnim_RedSurfFaceNorth,
    [ANIM_STD_GO_FASTEST_WEST]      = sAnim_RedSurfFaceWest,
    [ANIM_STD_GO_FASTEST_EAST]      = sAnim_RedSurfFaceEast,
    [ANIM_FIELD_MOVE]               = sAnim_RedFieldMove,
    [ANIM_VS_SEEKER]                = sAnim_RedVSSeeker,
    [ANIM_GET_ON_OFF_POKEMON_SOUTH] = sAnim_RedGetOnOffSurfSouth,
    [ANIM_GET_ON_OFF_POKEMON_NORTH] = sAnim_RedGetOnOffSurfNorth,
    [ANIM_GET_ON_OFF_POKEMON_WEST]  = sAnim_RedGetOnOffSurfWest,
    [ANIM_GET_ON_OFF_POKEMON_EAST]  = sAnim_RedGetOnOffSurfEast,
};

static const union AnimCmd sAnim_GreenSurfFaceSouth[] = {
    ANIMCMD_FRAME(24, 60),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenSurfFaceNorth[] = {
    ANIMCMD_FRAME(25, 60),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenSurfFaceWest[] = {
    ANIMCMD_FRAME(26, 60),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenSurfFaceEast[] = {
    ANIMCMD_FRAME(26, 60, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGetOnOffSurfSouth[] = {
    ANIMCMD_FRAME(24, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGetOnOffSurfNorth[] = {
    ANIMCMD_FRAME(25, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGetOnOffSurfWest[] = {
    ANIMCMD_FRAME(26, 32),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_GreenGetOnOffSurfEast[] = {
    ANIMCMD_FRAME(26, 32, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_GreenSurf[] = {
    [ANIM_STD_FACE_SOUTH]           = sAnim_GreenSurfFaceSouth,
    [ANIM_STD_FACE_NORTH]           = sAnim_GreenSurfFaceNorth,
    [ANIM_STD_FACE_WEST]            = sAnim_GreenSurfFaceWest,
    [ANIM_STD_FACE_EAST]            = sAnim_GreenSurfFaceEast,
    [ANIM_STD_GO_SOUTH]             = sAnim_GreenSurfFaceSouth,
    [ANIM_STD_GO_NORTH]             = sAnim_GreenSurfFaceNorth,
    [ANIM_STD_GO_WEST]              = sAnim_GreenSurfFaceWest,
    [ANIM_STD_GO_EAST]              = sAnim_GreenSurfFaceEast,
    [ANIM_STD_GO_FAST_SOUTH]        = sAnim_GreenSurfFaceSouth,
    [ANIM_STD_GO_FAST_NORTH]        = sAnim_GreenSurfFaceNorth,
    [ANIM_STD_GO_FAST_WEST]         = sAnim_GreenSurfFaceWest,
    [ANIM_STD_GO_FAST_EAST]         = sAnim_GreenSurfFaceEast,
    [ANIM_STD_GO_FASTER_SOUTH]      = sAnim_GreenSurfFaceSouth,
    [ANIM_STD_GO_FASTER_NORTH]      = sAnim_GreenSurfFaceNorth,
    [ANIM_STD_GO_FASTER_WEST]       = sAnim_GreenSurfFaceWest,
    [ANIM_STD_GO_FASTER_EAST]       = sAnim_GreenSurfFaceEast,
    [ANIM_STD_GO_FASTEST_SOUTH]     = sAnim_GreenSurfFaceSouth,
    [ANIM_STD_GO_FASTEST_NORTH]     = sAnim_GreenSurfFaceNorth,
    [ANIM_STD_GO_FASTEST_WEST]      = sAnim_GreenSurfFaceWest,
    [ANIM_STD_GO_FASTEST_EAST]      = sAnim_GreenSurfFaceEast,
    [ANIM_FIELD_MOVE]               = sAnim_GreenBikeFieldMove,
    [ANIM_VS_SEEKER]                = sAnim_GreenBikeVSSeeker,
    [ANIM_GET_ON_OFF_POKEMON_SOUTH] = sAnim_GreenGetOnOffSurfSouth,
    [ANIM_GET_ON_OFF_POKEMON_NORTH] = sAnim_GreenGetOnOffSurfNorth,
    [ANIM_GET_ON_OFF_POKEMON_WEST]  = sAnim_GreenGetOnOffSurfWest,
    [ANIM_GET_ON_OFF_POKEMON_EAST]  = sAnim_GreenGetOnOffSurfEast,
};

static const union AnimCmd sAnim_RedTakeOutRodSouth[] = {
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_FRAME(9, 4),
    ANIMCMD_FRAME(10, 4),
    ANIMCMD_FRAME(11, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedTakeOutRodNorth[] = {
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_FRAME(7, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedTakeOutRodWest[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedTakeOutRodEast[] = {
    ANIMCMD_FRAME(0, 4, .hFlip = TRUE),
    ANIMCMD_FRAME(1, 4, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 4, .hFlip = TRUE),
    ANIMCMD_FRAME(3, 4, .hFlip = TRUE),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedPutAwayRodSouth[] = {
    ANIMCMD_FRAME(11, 4),
    ANIMCMD_FRAME(10, 6),
    ANIMCMD_FRAME(9, 6),
    ANIMCMD_FRAME(8, 6),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedPutAwayRodNorth[] = {
    ANIMCMD_FRAME(7, 4),
    ANIMCMD_FRAME(6, 6),
    ANIMCMD_FRAME(5, 6),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedPutAwayRodWest[] = {
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedPutAwayRodEast[] = {
    ANIMCMD_FRAME(3, 4, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 4, .hFlip = TRUE),
    ANIMCMD_FRAME(1, 4, .hFlip = TRUE),
    ANIMCMD_FRAME(0, 4, .hFlip = TRUE),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedHookedPokemonSouth[] = {
    ANIMCMD_FRAME(10, 6),
    ANIMCMD_FRAME(11, 6),
    ANIMCMD_LOOP(1),
    ANIMCMD_FRAME(11, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedHookedPokemonNorth[] = {
    ANIMCMD_FRAME(6, 6),
    ANIMCMD_FRAME(7, 6),
    ANIMCMD_LOOP(1),
    ANIMCMD_FRAME(7, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedHookedPokemonWest[] = {
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_LOOP(1),
    ANIMCMD_FRAME(3, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_RedHookedPokemonEast[] = {
    ANIMCMD_FRAME(2, 6, .hFlip = TRUE),
    ANIMCMD_FRAME(3, 6, .hFlip = TRUE),
    ANIMCMD_LOOP(1),
    ANIMCMD_FRAME(3, 30, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_RedFish[] = {
    [ANIM_TAKE_OUT_ROD_SOUTH]   = sAnim_RedTakeOutRodSouth,
    [ANIM_TAKE_OUT_ROD_NORTH]   = sAnim_RedTakeOutRodNorth,
    [ANIM_TAKE_OUT_ROD_WEST]    = sAnim_RedTakeOutRodWest,
    [ANIM_TAKE_OUT_ROD_EAST]    = sAnim_RedTakeOutRodEast,
    [ANIM_PUT_AWAY_ROD_SOUTH]   = sAnim_RedPutAwayRodSouth,
    [ANIM_PUT_AWAY_ROD_NORTH]   = sAnim_RedPutAwayRodNorth,
    [ANIM_PUT_AWAY_ROD_WEST]    = sAnim_RedPutAwayRodWest,
    [ANIM_PUT_AWAY_ROD_EAST]    = sAnim_RedPutAwayRodEast,
    [ANIM_HOOKED_POKEMON_SOUTH] = sAnim_RedHookedPokemonSouth,
    [ANIM_HOOKED_POKEMON_NORTH] = sAnim_RedHookedPokemonNorth,
    [ANIM_HOOKED_POKEMON_WEST]  = sAnim_RedHookedPokemonWest,
    [ANIM_HOOKED_POKEMON_EAST]  = sAnim_RedHookedPokemonEast,
};

static const union AnimCmd sAnim_GreenTakeOutRodEast[] = {
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(13, 4),
    ANIMCMD_FRAME(14, 4),
    ANIMCMD_FRAME(15, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_GreenPutAwayRodEast[] = {
    ANIMCMD_FRAME(15, 4),
    ANIMCMD_FRAME(14, 4),
    ANIMCMD_FRAME(13, 4),
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_GreenHookedPokemonEast[] = {
    ANIMCMD_FRAME(14, 6),
    ANIMCMD_FRAME(15, 6),
    ANIMCMD_LOOP(1),
    ANIMCMD_FRAME(15, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_GreenFish[] = {
    [ANIM_TAKE_OUT_ROD_SOUTH]   = sAnim_RedTakeOutRodSouth,
    [ANIM_TAKE_OUT_ROD_NORTH]   = sAnim_RedTakeOutRodNorth,
    [ANIM_TAKE_OUT_ROD_WEST]    = sAnim_RedTakeOutRodWest,
    [ANIM_TAKE_OUT_ROD_EAST]    = sAnim_GreenTakeOutRodEast,
    [ANIM_PUT_AWAY_ROD_SOUTH]   = sAnim_RedPutAwayRodSouth,
    [ANIM_PUT_AWAY_ROD_NORTH]   = sAnim_RedPutAwayRodNorth,
    [ANIM_PUT_AWAY_ROD_WEST]    = sAnim_RedPutAwayRodWest,
    [ANIM_PUT_AWAY_ROD_EAST]    = sAnim_GreenPutAwayRodEast,
    [ANIM_HOOKED_POKEMON_SOUTH] = sAnim_RedHookedPokemonSouth,
    [ANIM_HOOKED_POKEMON_NORTH] = sAnim_RedHookedPokemonNorth,
    [ANIM_HOOKED_POKEMON_WEST]  = sAnim_RedHookedPokemonWest,
    [ANIM_HOOKED_POKEMON_EAST]  = sAnim_GreenHookedPokemonEast,
};

static const union AnimCmd *const sAnimTable_RedTauros[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_RedFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_RedFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_RedFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_RedFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_RedGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_RedGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_RedGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_RedGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_RedGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_RedGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_RedGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_RedGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_RedGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_RedGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_RedGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_RedGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_RedGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_RedGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_RedGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_RedGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_RedBikeFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_RedBikeVSSeeker,
};

static const union AnimCmd *const sAnimTable_RedStoutland[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_RedFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_RedFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_RedFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_RedFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_RedGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_RedGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_RedGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_RedGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_RedGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_RedGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_RedGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_RedGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_RedGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_RedGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_RedGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_RedGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_RedGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_RedGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_RedGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_RedGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_RedBikeFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_RedBikeVSSeeker,
};

static const union AnimCmd *const sAnimTable_RedMudsdale[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_RedFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_RedFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_RedFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_RedFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_RedGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_RedGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_RedGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_RedGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_RedGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_RedGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_RedGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_RedGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_RedGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_RedGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_RedGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_RedGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_RedGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_RedGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_RedGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_RedGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_RedBikeFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_RedBikeVSSeeker,
};

static const union AnimCmd sAnim_RedMachampFieldMove[] = {
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(13, 4),
    ANIMCMD_FRAME(14, 4),
    ANIMCMD_FRAME(15, 4),
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RedMachampVSSeeker[] = {
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(13, 4),
    ANIMCMD_FRAME(14, 4),
    ANIMCMD_FRAME(17, 4),
    ANIMCMD_LOOP(0),
    ANIMCMD_FRAME(18, 4),
    ANIMCMD_FRAME(19, 4),
    ANIMCMD_LOOP(6),
    ANIMCMD_FRAME(17, 4),
    ANIMCMD_FRAME(13, 4),
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_RedMachamp[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_GreenFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_GreenFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_GreenFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_GreenFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_GreenGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_GreenGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_GreenGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_GreenGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_GreenGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_GreenGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_GreenGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_GreenGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_GreenGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_GreenGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_GreenGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_GreenGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_GreenGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_GreenGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_GreenGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_GreenGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_RedMachampFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_RedMachampVSSeeker,
};

static const union AnimCmd *const sAnimTable_GreenTauros[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_GreenFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_GreenFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_GreenFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_GreenFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_GreenGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_GreenGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_GreenGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_GreenGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_GreenGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_GreenGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_GreenGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_GreenGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_GreenGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_GreenGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_GreenGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_GreenGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_GreenGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_GreenGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_GreenGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_GreenGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_RedMachampFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_RedMachampVSSeeker,
};

static const union AnimCmd *const sAnimTable_GreenStoutland[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_GreenFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_GreenFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_GreenFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_GreenFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_GreenGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_GreenGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_GreenGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_GreenGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_GreenGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_GreenGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_GreenGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_GreenGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_GreenGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_GreenGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_GreenGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_GreenGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_GreenGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_GreenGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_GreenGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_GreenGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_RedMachampFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_RedMachampVSSeeker,
};

static const union AnimCmd *const sAnimTable_GreenMudsdale[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_GreenFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_GreenFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_GreenFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_GreenFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_GreenGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_GreenGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_GreenGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_GreenGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_GreenGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_GreenGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_GreenGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_GreenGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_GreenGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_GreenGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_GreenGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_GreenGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_GreenGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_GreenGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_GreenGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_GreenGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_RedMachampFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_RedMachampVSSeeker,
};

static const union AnimCmd *const sAnimTable_GreenMachamp[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_GreenFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_GreenFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_GreenFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_GreenFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_GreenGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_GreenGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_GreenGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_GreenGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_GreenGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_GreenGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_GreenGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_GreenGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_GreenGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_GreenGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_GreenGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_GreenGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_GreenGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_GreenGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_GreenGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_GreenGoFastestEast,
    [ANIM_FIELD_MOVE]           = sAnim_RedMachampFieldMove,
    [ANIM_VS_SEEKER]            = sAnim_RedMachampVSSeeker,
};

// For indicating a VS Seeker rematch
static const union AnimCmd sAnim_RaiseHand[] = {
    ANIMCMD_FRAME(9, 0),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_Standard[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_RedFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_RedFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_RedFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_RedFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_RedGoSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_RedGoNorth,
    [ANIM_STD_GO_WEST]          = sAnim_RedGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_RedGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_RedGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_RedGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_RedGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_RedGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_RedGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_RedGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_RedGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_RedGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_RedGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_RedGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_RedGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_RedGoFastestEast,
    [ANIM_RAISE_HAND]           = sAnim_RaiseHand,
};

static const union AnimCmd sAnim_NurseBow[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(3, 32),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_Nurse[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_RedFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_RedFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_RedFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_RedFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_RedFaceSouth,
    [ANIM_STD_GO_NORTH]         = sAnim_RedFaceNorth,
    [ANIM_STD_GO_WEST]          = sAnim_RedFaceWest,
    [ANIM_STD_GO_EAST]          = sAnim_RedFaceEast,
    [ANIM_STD_GO_FAST_SOUTH]    = NULL,
    [ANIM_STD_GO_FAST_NORTH]    = NULL,
    [ANIM_STD_GO_FAST_WEST]     = NULL,
    [ANIM_STD_GO_FAST_EAST]     = NULL,
    [ANIM_STD_GO_FASTER_SOUTH]  = NULL,
    [ANIM_STD_GO_FASTER_NORTH]  = NULL,
    [ANIM_STD_GO_FASTER_WEST]   = NULL,
    [ANIM_STD_GO_FASTER_EAST]   = NULL,
    [ANIM_STD_GO_FASTEST_SOUTH] = NULL,
    [ANIM_STD_GO_FASTEST_NORTH] = NULL,
    [ANIM_STD_GO_FASTEST_WEST]  = NULL,
    [ANIM_STD_GO_FASTEST_EAST]  = NULL,
    [ANIM_NURSE_BOW]            = sAnim_NurseBow,
};

static const union AnimCmd sAnim_StayStill[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_Inanimate[] = {
    [ANIM_STAY_STILL] = sAnim_StayStill
};

static const union AnimCmd sAnim_RockBreak[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_RockSmashRock[] = {
    [ANIM_STAY_STILL]      = sAnim_StayStill,
    [ANIM_REMOVE_OBSTACLE] = sAnim_RockBreak,
};

static const union AnimCmd sAnim_TreeCut[] = {
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_CutTree[] = {
    [ANIM_STAY_STILL]      = sAnim_StayStill,
    [ANIM_REMOVE_OBSTACLE] = sAnim_TreeCut,
};

static const union AnimCmd sAnim_RaidDenActive[] = {
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_RaidDen[] = {
    [ANIM_STAY_STILL]        = sAnim_StayStill,
    [ANIM_ACTIVATE_RAID_DEN] = sAnim_RaidDenActive,
};

static const union AnimCmd sAnim_HoOhFlapWings[] = {
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_HoOhStayStill[] = {
    ANIMCMD_FRAME(3, 16),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnimTable_HoOh[] = {
    [ANIM_STD_FACE_SOUTH]       = sAnim_RedFaceSouth,
    [ANIM_STD_FACE_NORTH]       = sAnim_RedFaceNorth,
    [ANIM_STD_FACE_WEST]        = sAnim_RedFaceWest,
    [ANIM_STD_FACE_EAST]        = sAnim_RedFaceEast,
    [ANIM_STD_GO_SOUTH]         = sAnim_HoOhFlapWings,
    [ANIM_STD_GO_NORTH]         = sAnim_HoOhStayStill,
    [ANIM_STD_GO_WEST]          = sAnim_RedGoWest,
    [ANIM_STD_GO_EAST]          = sAnim_RedGoEast,
    [ANIM_STD_GO_FAST_SOUTH]    = sAnim_RedGoFastSouth,
    [ANIM_STD_GO_FAST_NORTH]    = sAnim_RedGoFastNorth,
    [ANIM_STD_GO_FAST_WEST]     = sAnim_RedGoFastWest,
    [ANIM_STD_GO_FAST_EAST]     = sAnim_RedGoFastEast,
    [ANIM_STD_GO_FASTER_SOUTH]  = sAnim_RedGoFasterSouth,
    [ANIM_STD_GO_FASTER_NORTH]  = sAnim_RedGoFasterNorth,
    [ANIM_STD_GO_FASTER_WEST]   = sAnim_RedGoFasterWest,
    [ANIM_STD_GO_FASTER_EAST]   = sAnim_RedGoFasterEast,
    [ANIM_STD_GO_FASTEST_SOUTH] = sAnim_RedGoFastestSouth,
    [ANIM_STD_GO_FASTEST_NORTH] = sAnim_RedGoFastestNorth,
    [ANIM_STD_GO_FASTEST_WEST]  = sAnim_RedGoFastestWest,
    [ANIM_STD_GO_FASTEST_EAST]  = sAnim_RedGoFastestEast,
};
