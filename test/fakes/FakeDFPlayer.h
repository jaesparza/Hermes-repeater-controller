// Controls and records the fake DFRobotDFPlayerMini (fake_dfplayer.cpp).
#ifndef FAKE_DFPLAYER_H
#define FAKE_DFPLAYER_H

namespace fake {

struct DFPlayerState
{
  bool beginResult;  // What begin() returns: false = player not answering
  int beginCalls;
  int volume;        // Last volume set, -1 if never
  int eq;            // Last EQ set, -1 if never
  int lastPlayed;    // Last track passed to play(), -1 if never
  int playCalls;
  int stopCalls;
};

extern DFPlayerState dfplayer;

// Player answers, nothing played yet.
void resetDFPlayer();

} // namespace fake

#endif // FAKE_DFPLAYER_H
