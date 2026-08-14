###############################
### Author: Reymon Dev      ###
### Datum: 09. August. 2026 ###
### Aktua: 09. August. 2026 ###
### Lizenz: AGPL-3-or-later ###
###############################

############################################
### Identifie for entity and contraparte ###
############################################

CREATE TABLE IF NOT EXISTS FINMA_COUNTERPARTIES_V1 (
	id				UUID PRIMARY KEY,
	lei_code 		CHAR(20) NOT NULL,
	internal_id		VARCHAR(50),
	legal_name		VARCHAR(255) NOT NULL,
	country_code	CHAR(2) NOT NULL,
	is_swiss_dealer BOOLEAN NOT NULL,
	created_at		TIMESTAMPTZ NOT NULL DEFAULT CURRENT_TIMESTAMP
);

##################################################
### Available finace instruments at CH trading ###
##################################################

CREATE TABLE IF NOT EXISTS FINMA_INSTRUMENTS_V1 (
	isin			CHAR(12) PRIMARY KEY,
	instrument_type VARCHAR(30) NOT NULL,
	trading_venue	VARCHAR(50) NOT NULL,
	reportable		BOOLEAN NOT NULL,
	underlying_isin	CHAR(12),
	weighting_pct	NUMERIC(5, 2)
);

##################################################
### - Orders (Art. 38 obligation)              ###
### - Apprend-only: never use update or delete ###
##################################################

CREATE TABLE IF NOT EXISTS FINMA_ORDERS_V1 (
	id				UUID PRIMARY KEY,
	isin			CHAR(12) NOT NULL REFERENCES FINMA_INSTRUMENTS_V1(isin),
	counterpary_id	UUID NOT NULL REFERENCES counterparties(id),
	side			VARCHAR(4) NOT NULL CHECK (side IN ('BUY', 'SELL')),
	order_type		VARCHAR(20) NOT NULL,
	price			NUMERIC(18, 6),
	quantity		NUMERIC(18, 6) NOT NULL,
	entry_timestamp	TIMESTAMPTZ(6) NOT NULL,
	venue			VARCHAR(50) NOT NULL,
	trader_id		VARCHAR(50) NOT NULL,
	algo_flag		BOOLEAN DEFAULT FALSE,
	parent_order_id	UUID REFERENCES FINMA_ORDERS_V1(id),
	status			VARCHAR(20) NOT NULL

);

##############################
### Transactions (Art. 39) ###
##############################

CREATE TABLE IF NOT EXISTS FINMA_TRANSACTIONS_V1 (
	id						UUID PRIMARY KEY,
	order_id				UUID NOT NULL REFERENCES FINMA_ORDERS_V1(id),
	isin					CHAR(12) NOT NULL REFERENCES FINMA_INSTRUMENTS_V1(isin),
	counterpary_id			UUID NOT NULL REFERENCES FINMA_COUNTERPARTIES_V1(id),
	execution_price 		NUMERIC(18, 6) NOT NULL,
	execution_quantity		NUMERIC(18, 6) NOT NULL,
	execution_timestamp 	TIMESTAMPTZ(6) NOT NULL,
	venue					VARCHAR(50) NOT NULL,
	reporting_format		VARCHAR(20) NOT NULL,
	repository_ack_id		VARCHAR(100),
	reported_at				TIMESTAMPTZ(6),
	reporting_deadline_met	BOOLEAN
);

#########################################################################
### Cotizaciones del market maker (obligación específica de liquidez) ###
#########################################################################

CREATE TABLE IF NOT EXISTS FINMA_QUOTES_V1 (
	id						UUID PRIMARY KEY,
	isin					CHAR(12) NOT NULL REFERENCES FINMA_INSTRUMENTS_V1(isin),
	bid_price				NUMERIC(18,6),
	ask_price				NUMERIC(18,6),
	bid_size				NUMERIC(18,6),
	ask_size				NUMERIC(18,6),
	quote_timestamp			TIMESTAMPTZ(6) NOT NULL,
	withdrawn_at			TIMESTAMPTZ(6),           -- nunca se borra, se marca como retirada
	venue					VARCHAR(50) NOT NULL
);

###################################################################
### Comunicaciones asociadas (llamadas, chat, correo)           ###
### Retención mínima 2 años según práctica supervisora de FINMA ###
###################################################################

CREATE TABLE IF NOT EXISTS FINMA_COMUNICATIONS_LOG (
	id					UUID PRIMARY KEY,
	related_order_id	UUID REFERENCES FINMA_ORDERS_V1(id),
	channel				VARCHAR(20) NOT NULL,      -- phone, chat, email
	recording_path		TEXT NOT NULL,             -- referencia a almacenamiento inalterable (WORM)
	captured_at			TIMESTAMPTZ(6) NOT NULL,
	retention_until		DATE NOT NULL              -- calculado: captured_at + política interna
);

##########################################################################
### Auditoría / control de integridad (evidencia ante disputa - GeBüV) ###
##########################################################################

CREATE TABLE IF NOT EXISTS FINMA_AUDIT_LOG (
	audit_id		BIGSERIAL PRIMARY KEY,
	table_name		VARCHAR(50) NOT NULL,
	record_id		UUID NOT NULL,
	action			VARCHAR(20) NOT NULL,     -- INSERT (nunca UPDATE/DELETE reales)
	actor			VARCHAR(50) NOT NULL,
	hash_of_record	CHAR(64) NOT NULL,        -- SHA-256 para prueba de no-alteración
	logged_at		TIMESTAMPTZ(6) NOT NULL DEFAULT CURRENT_TIMESTAMP
);