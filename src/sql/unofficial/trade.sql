###############################
### Autor: Reymon Dev       ###
### Datum: 13. August. 2026 ###
### Aktua: 13. August. 2026 ###
### Lizenz: AGPL-3-or-later ###
###############################

CREATE TABLE IF NOT EXISTS Trade (
	id       INTEGER PRIMARY KEY,
	type     VARCHAR(4) NOT NULL CHECK (type IN ('BUY', 'SELL')),
	price    DECIMAL(4) NOT NULL,
	quantity DECIMAL(6) NOT NULL,
	opening_time DATE   NOT NULL,
	close_time   DATE   NOT NULL
);