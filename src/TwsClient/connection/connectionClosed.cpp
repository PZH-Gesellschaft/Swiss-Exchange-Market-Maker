// *******************************
// *** Autor: Reymon Dev       ***
// *** Datum: 08. Juli. 2026   ***
// *** Aktua: 06. August. 2026 ***
// *** Lizenz: AGPL-3-or-later ***
// *******************************

// *****************
// *** Libraries ***
// *****************

#include <iostream>
#include <TwsClient.hpp>

// ****************
// *** Function ***
// ****************

void TwsClient::connectionClosed() {

	std::cout << "Connection Closed" << std::endl;

}