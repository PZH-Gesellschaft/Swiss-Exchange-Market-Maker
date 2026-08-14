###############################
### Autor: Reymon Dev       ###
### Datum: 13. August. 2026 ###
### Aktua: 13. August. 2026 ###
### Lizenz: AGPL-3-or-later ###
###############################

CREATE TABLE IF NOT EXISTS User (

	id         INTEGER PRIMARY KEY AUTOINCREMENT,
	day_time   DATE NOT NULL CHECK (day_time IS date(day_time)),
	name       VARCHAR(255) NOT NULL,
	instrument VARCHAR(10)  NOT NULL REFERENCES Instrument(symbol),
	trade      INTEGER      NOT NULL REFERENCES Trade(id)

);

INSERT OR REPLACE INTO User VALUES(0, '2026-08-13', 'Eduardo & Tonatiuh', 'GLKBN', 0);