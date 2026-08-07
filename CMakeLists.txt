cmake_minimum_required(VERSION 3.16)
project(PokerBot LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Homebrew installs libomp outside the default search path on macOS.
if(APPLE AND NOT DEFINED OpenMP_ROOT)
    execute_process(COMMAND brew --prefix libomp
                    OUTPUT_VARIABLE HOMEBREW_LIBOMP
                    OUTPUT_STRIP_TRAILING_WHITESPACE
                    ERROR_QUIET)
    if(HOMEBREW_LIBOMP)
        set(OpenMP_ROOT "${HOMEBREW_LIBOMP}")
    endif()
endif()

find_package(OpenMP)

set(POKERBOT_INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/PokerBot/Abstractions
    ${CMAKE_CURRENT_SOURCE_DIR}/PokerBot/Abstractions/Isomorphisms
    ${CMAKE_CURRENT_SOURCE_DIR}/PokerBot/Abstractions/K_means_pp
    ${CMAKE_CURRENT_SOURCE_DIR}/PokerBot/Abstractions/EMD
    ${CMAKE_CURRENT_SOURCE_DIR}/PokerBot/Evaluator
    ${CMAKE_CURRENT_SOURCE_DIR}/PokerBot/LiveBot
)

# ---------------------------------------------------------------------------
# pokerbot_core - everything both programs share.
#
# State.cpp/Trainer.cpp and LiveBot/LiveState.cpp/LiveTrainer.cpp define the
# same class names (State, PlayState, ChanceState, TerminalState, Trainer), so
# they can never end up in one binary. They stay out of this library and go
# into exactly one executable each.
# ---------------------------------------------------------------------------
add_library(pokerbot_core STATIC
    PokerBot/Abstractions/Deck.cpp
    PokerBot/Abstractions/EMDTable.cpp
    PokerBot/Abstractions/GlobalsAbs.cpp
    PokerBot/Abstractions/Infoset.cpp
    PokerBot/Abstractions/OCHS.cpp
    PokerBot/Abstractions/Random.cpp
    PokerBot/Abstractions/Utils.cpp
    PokerBot/Abstractions/K_means_pp/KmeansAlg.cpp
    PokerBot/Abstractions/Isomorphisms/hand_index.c
    PokerBot/Abstractions/Isomorphisms/deck.c
    PokerBot/Evaluator/PokerEvaluator.cpp
    PokerBot/Evaluator/pokerlib.cpp
    PokerBot/Evaluator/mtrand.cpp
)
target_include_directories(pokerbot_core PUBLIC ${POKERBOT_INCLUDE_DIRS})

if(OpenMP_CXX_FOUND)
    target_link_libraries(pokerbot_core PUBLIC OpenMP::OpenMP_CXX)
else()
    message(WARNING
        "OpenMP not found - abstraction generation will run single-threaded. "
        "On macOS: brew install libomp")
endif()

# ---------------------------------------------------------------------------
# trainer - blueprint computation (MCCFR). Entry point: AbsMain.cpp
# ---------------------------------------------------------------------------
add_executable(trainer
    PokerBot/Abstractions/AbsMain.cpp
    PokerBot/Abstractions/State.cpp
    PokerBot/Abstractions/Trainer.cpp
)
target_link_libraries(trainer PRIVATE pokerbot_core)

# ---------------------------------------------------------------------------
# livebot - real-time play against the blueprint. Entry point: StartLive.cpp
# ---------------------------------------------------------------------------
add_executable(livebot
    PokerBot/LiveBot/StartLive.cpp
    PokerBot/LiveBot/LiveState.cpp
    PokerBot/LiveBot/LiveTrainer.cpp
    PokerBot/LiveBot/Bayesian.cpp
    PokerBot/LiveBot/CardTranslation.cpp
)
target_link_libraries(livebot PRIVATE pokerbot_core)

# ---------------------------------------------------------------------------
# lbr - evaluation harness. Shares State/Trainer with the trainer target, so it
# measures the same game tree the blueprint was trained on.
# ---------------------------------------------------------------------------
add_executable(lbr
    PokerBot/Eval/EvalMain.cpp
    PokerBot/Eval/Match.cpp
    PokerBot/Eval/Agents.cpp
    PokerBot/Eval/LBR.cpp
    PokerBot/Abstractions/State.cpp
)
target_link_libraries(lbr PRIVATE pokerbot_core)

# ---------------------------------------------------------------------------
# gentable - writes HandRanks.dat, the 2+2 evaluator lookup table (~124 MB).
# Deliberately not linked against pokerbot_core: it only needs the raw
# evaluator, and pokerbot_core's Evaluator singleton wants HandRanks.dat to
# already exist.
# ---------------------------------------------------------------------------
add_executable(gentable
    PokerBot/Evaluator/generate_table.cpp
    PokerBot/Evaluator/pokerlib.cpp
    PokerBot/Evaluator/mtrand.cpp
)
target_include_directories(gentable PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/PokerBot/Evaluator)

# ---------------------------------------------------------------------------
# Not built: PokerBot/Abstractions/create_ochs.cpp, Evaluator/test.cpp,
# Abstractions/EMD/testdist.cpp, Abstractions/Isomorphisms/check-main.c and
# Abstractions/K_means_pp/main.cpp each carry their own main() and are
# standalone scratch tools. Several still contain absolute paths from the
# original author's machine.
#
# Runtime note: the binaries resolve data files relative to the working
# directory (./Evaluator/HandRanks.dat, ./EMDTurnTable.txt, ./myfile.binary,
# ...), so run them from whichever directory holds those files.
# ---------------------------------------------------------------------------
