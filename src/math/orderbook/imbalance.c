// *******************************
// *** Autor: Reymon Dev       ***
// *** Datum: 30. Juli. 2026   ***
// *** Aktua: 30. Juli. 2026   ***
// *** Lizenz: AGPL-3-or-later ***
// *******************************

// *****************
// *** Libraries ***
// *****************

#include <TwsClient.h>

// ****************
// *** Function ***
// ****************

double sxmm_orderbook_imbalance(double Qb, double Qa) {
	return (Qb / (Qb + Qa));
}