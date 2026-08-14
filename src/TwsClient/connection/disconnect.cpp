// *******************************
// *** Autor: Reymon Dev       ***
// *** Datum: 08. Juli. 2026   ***
// *** Aktua: 08. Juli. 2026   ***
// *** Lizenz: AGPL-3-or-later ***
// *******************************

// *****************
// *** Libraries ***
// *****************

#include <cstdio>
#include <TwsClient.hpp>

// ****************
// *** Function ***
// ****************

void TwsClient::disconnect() const {

	m_pClient->eDisconnect();

	puts("Disconnected");
}