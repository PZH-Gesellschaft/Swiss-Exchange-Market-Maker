// ###############################
// ### Autor: Reymon Dev       ###
// ### Datum: 06. August. 2026 ###
// ### Aktua: 06. August. 2026 ###
// ### Lizenz: AGPL-3-or-later ###
// ###############################

// #################
// ### Libraries ###
// #################

#include <stdio.h>
#include <iostream>
#include <ctime>
#include <thread>
#include <chrono>
#include <fstream>
#include <cstdint>

#include <TwsClient.hpp>

// ################
// ### Function ###
// ################

void TwsClient::start(SXMMJson* json, SXMMSetting* setting, SXMMFileWatcher* watcher) {

	// ************************
	// *** Define Variables ***
	// ************************

	time_t now;

	// ****************************
	// *** Initialize Variables ***
	// ****************************

	now       = time(NULL);
	m_json    = json;    // Get a pointer to the setting file for use in all private methods
	m_setting = setting; // Get a pointer to the setting structure for use in all private methods
	m_watcher = watcher; // Get a pointer to the watcher handle for use in all private methods

	if (m_json == NULL || m_json == nullptr)
		return;

	if (m_setting == NULL || m_setting == nullptr)
		return;

	if (m_watcher == NULL || m_watcher == nullptr)
		return;

	// *******************
	// *** Update Data ***
	// *******************

	// Verifie if file change
	if(sxmm_file_watcher_check(watcher) == SXMM_ST_WATCHER_CHANGE) {
			json    -> update(json);
			setting -> update_params(setting, m_json);
	}

	if (setting -> exit)
		m_state = ST_DISCONNECT;

	// ****************
	// *** Selector ***
	// ****************

	switch (m_state) {

		case ST_PING: {
			reqCurrentTime();
			break;
		}

		case ST_PING_ACK: {
		
			if(m_sleepDeadline < now) {
				disconnect();
				return;
			}
			
			break;
		}
		
		case ST_IDLE: {
		
			if(m_sleepDeadline < now) {
				m_state = ST_PING;
				return;
			}
		
			break;
		}

		case ST_DISCONNECT: {
			disconnect();
			return;
		}

	}

	// **************************
	// *** Wait for Responses ***
	// **************************

	m_osSignal.waitForSignal();
	errno = 0;
	m_pReader -> processMsgs();
}