// *******************************
// *** Autor: Reymon Dev       ***
// *** Datum: 08. Juli. 2026   ***
// *** Aktua: 08. Juli. 2026   ***
// *** Lizenz: AGPL-3-or-later ***
// *******************************

// *****************
// *** Libraries ***
// *****************

#include <TwsClient.hpp>

// ****************
// *** Function ***
// ****************

void TwsClient::reqCurrentTime() {

	puts("Requesting Current Time");

	// set ping deadline to "now + n seconds"
	m_sleepDeadline = time(NULL) + PING_DEADLINE;

	m_state = ST_PING_ACK;

	m_pClient->reqCurrentTime();

}