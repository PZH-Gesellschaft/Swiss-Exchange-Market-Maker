###############################
### Autor: Reymon Dev       ###
### Datum: 13. August. 2026 ###
### Aktua: 13. August. 2026 ###
### Lizenz: AGPL-3-or-later ###
###############################

CREATE TABLE IF NOT EXISTS Instrument (

	symbol     VARCHAR(10) PRIMARY KEY,
	exchange   VARCHAR(10) NOT NULL,
	country    CHAR(2) NOT NULL,
	currency   CHAR(3) NOT NULL

);