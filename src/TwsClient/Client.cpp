// **********************************
// *** Author: Enosis Technology  ***
// *** Date:   April 04 from 2026 ***
// *** Update: April 16 from 2026 ***
// *** License: AGPL-3-or-later   ***
// **********************************

/*

// ***********************************
// *** Enosis Technology Libraries ***
// ***********************************

#include <TwsClient.hpp>

// ***********************
// *** Class Functions ***
// ***********************

TwsClient::TwsClient():

	  m_osSignal(2000)//2-seconds timeout
	, m_pClient(new EClientSocket(this, &m_osSignal))
	, m_state(ST_CONNECT)
	, m_sleepDeadline(0)
	, m_orderId(0)
	, m_extraAuth(false)

{}

TwsClient::~TwsClient() {

}

// *************************
// *** OrderId Functions ***
// *************************

void TwsClient::nextValidId(OrderId orderId) {

	m_orderId = orderId;
	m_state = ST_ORDEROPERATIONS;

}

OrderId TwsClient::nextId() {

	m_orderId = m_orderId + 1;

	return m_orderId;
}

// ****************************
// *** Connection Functions ***
// ****************************

bool TwsClient::connect(const char* name, int one, int two) {

	return true;
}

void TwsClient::disconnect() const {

}

bool TwsClient::isConnected() const {

	return true;
}

void TwsClient::connectionClosed() {

}

// *************
// *** Error ***
// *************

void TwsClient::error(int id, time_t errorTime, int errorCode, const std::string& errorString, const std::string& advancedOrderRejectJson) {
	
}

// **********************
// *** Time Functions ***
// **********************

void TwsClient::currentTime(long time) {

}

void TwsClient::currentTimeInMillis(time_t timeInMillis) {

}

// ***************
// *** Tickers ***
// ***************

void TwsClient::tickPrice(TickerId tickerId, TickType field, double price, const TickAttrib& attribs) {

}

void TwsClient::tickSize(TickerId tickerId, TickType field, Decimal size) {

}

void TwsClient::tickString(TickerId tickerId, TickType tickType, const std::string& value) {

}

void TwsClient::tickGeneric(TickerId tickerId, TickType tickType, double value) {

}

void TwsClient::tickEFP(TickerId tickerId, TickType tickType, double basisPoints, const std::string& formattedBasisPoints, double totalDividends, int holdDays, const std::string& futureLastTradeDate, double dividendImpact, double dividendsToLastTradeDate) {

}

void TwsClient::tickOptionComputationOperation() {

}

void TwsClient::tickSnapshotEnd(int reqId) {

}

// *************
// *** Delta ***
// *************

void TwsClient::deltaNeutralValidation(int reqId, const DeltaNeutralContract& deltaNeutralContract) {

}

// ****************
// *** Accounts ***
// ****************

void TwsClient::managedAccounts(const std::string& accountsList) {

}

void TwsClient::accountSummary(int reqId, const std::string& account, const std::string& tag, const std::string& value, const std::string& currency) {

}

void TwsClient::accountSummaryEnd(int reqId) {

}

void TwsClient::updateAccountValue(const std::string& key, const std::string& val, const std::string& currency, const std::string& accountName) {

}

// ******************
// *** Portafolio ***
// ******************

// *************
// *** Bonds ***
// *************

void TwsClient::bondContractDetails(int reqId, const ContractDetails& contractDetails) {

}

// **************************
// *** Protobuf Functions ***
// **************************

// protobuf
#if !defined(USE_WIN_DLL)
void TwsClient::execDetailsProtoBuf(const protobuf::ExecutionDetails& executionDetailsProto) {}
void TwsClient::execDetailsEndProtoBuf(const protobuf::ExecutionDetailsEnd& executionDetailsEndProto) {}
void TwsClient::orderStatusProtoBuf(const protobuf::OrderStatus& orderStatusProto) {}
void TwsClient::openOrderProtoBuf(const protobuf::OpenOrder& openOrderProto) {}
void TwsClient::openOrdersEndProtoBuf(const protobuf::OpenOrdersEnd& openOrderEndProto) {}
void TwsClient::errorProtoBuf(const protobuf::ErrorMessage& errorProto) {}
void TwsClient::completedOrderProtoBuf(const protobuf::CompletedOrder& completedOrderProto) {}
void TwsClient::completedOrdersEndProtoBuf(const protobuf::CompletedOrdersEnd& completedOrdersEndProto) {}
void TwsClient::orderBoundProtoBuf(const protobuf::OrderBound& orderBoundProto) {}
void TwsClient::contractDataProtoBuf(const protobuf::ContractData& contractDataProto) {}
void TwsClient::bondContractDataProtoBuf(const protobuf::ContractData& contractDataProto) {}
void TwsClient::contractDataEndProtoBuf(const protobuf::ContractDataEnd& contractDataEndProto) {}
void TwsClient::tickPriceProtoBuf(const protobuf::TickPrice& tickPriceProto) {}
void TwsClient::tickSizeProtoBuf(const protobuf::TickSize& tickSizeProto) {}
void TwsClient::tickOptionComputationProtoBuf(const protobuf::TickOptionComputation& tickOptionComputationProto) {}
void TwsClient::tickGenericProtoBuf(const protobuf::TickGeneric& tickGenericProto) {}
void TwsClient::tickStringProtoBuf(const protobuf::TickString& tickStringProto) {}
void TwsClient::tickSnapshotEndProtoBuf(const protobuf::TickSnapshotEnd& tickSnapshotEndProto) {}
void TwsClient::updateMarketDepthProtoBuf(const protobuf::MarketDepth& marketDepthProto) {}
void TwsClient::updateMarketDepthL2ProtoBuf(const protobuf::MarketDepthL2& marketDepthL2Proto) {}
void TwsClient::marketDataTypeProtoBuf(const protobuf::MarketDataType& marketDataTypeProto) {}
void TwsClient::tickReqParamsProtoBuf(const protobuf::TickReqParams& tickReqParamnsProto) {}
void TwsClient::updateAccountValueProtoBuf(const protobuf::AccountValue& accountValueProto) {}
void TwsClient::updatePortfolioProtoBuf(const protobuf::PortfolioValue& portfolioValueProto) {}
void TwsClient::updateAccountTimeProtoBuf(const protobuf::AccountUpdateTime& accountUpdateTimeProto) {}
void TwsClient::accountDataEndProtoBuf(const protobuf::AccountDataEnd& accountDataEndProto) {}
void TwsClient::managedAccountsProtoBuf(const protobuf::ManagedAccounts& managedAccountsProto) {}
void TwsClient::positionProtoBuf(const protobuf::Position& positionProto) {}
void TwsClient::positionEndProtoBuf(const protobuf::PositionEnd& positionEndProto) {}
void TwsClient::accountSummaryProtoBuf(const protobuf::AccountSummary& accountSummaryProto) {}
void TwsClient::accountSummaryEndProtoBuf(const protobuf::AccountSummaryEnd& accountSummaryEndProto) {}
void TwsClient::positionMultiProtoBuf(const protobuf::PositionMulti& positionMultiProto) {}
void TwsClient::positionMultiEndProtoBuf(const protobuf::PositionMultiEnd& positionMultiEndProto) {}
void TwsClient::accountUpdateMultiProtoBuf(const protobuf::AccountUpdateMulti& accountUpdateMultiProto) {}
void TwsClient::accountUpdateMultiEndProtoBuf(const protobuf::AccountUpdateMultiEnd& accountUpdateMultiEndProto) {}
void TwsClient::historicalDataProtoBuf(const protobuf::HistoricalData& historicalDataProto) {}
void TwsClient::historicalDataUpdateProtoBuf(const protobuf::HistoricalDataUpdate& historicalDataUpdateProto) {}
void TwsClient::historicalDataEndProtoBuf(const protobuf::HistoricalDataEnd& historicalDataEndProto) {}
void TwsClient::realTimeBarTickProtoBuf(const protobuf::RealTimeBarTick& realTimeBarTickProto) {}
void TwsClient::headTimestampProtoBuf(const protobuf::HeadTimestamp& headTimestampProto) {}
void TwsClient::histogramDataProtoBuf(const protobuf::HistogramData& histogramDataProto) {}
void TwsClient::historicalTicksProtoBuf(const protobuf::HistoricalTicks& historicalTicksProto) {}
void TwsClient::historicalTicksBidAskProtoBuf(const protobuf::HistoricalTicksBidAsk& historicalTicksBidAskProto) {}
void TwsClient::historicalTicksLastProtoBuf(const protobuf::HistoricalTicksLast& historicalTicksLastProto) {}
void TwsClient::tickByTickDataProtoBuf(const protobuf::TickByTickData& tickByTickDataProto) {}
void TwsClient::updateNewsBulletinProtoBuf(const protobuf::NewsBulletin& newsBulletinProto) {}
void TwsClient::newsArticleProtoBuf(const protobuf::NewsArticle& newsArticleProto) {}
void TwsClient::newsProvidersProtoBuf(const protobuf::NewsProviders& newsProvidersProto) {}
void TwsClient::historicalNewsProtoBuf(const protobuf::HistoricalNews& historicalNewsProto) {}
void TwsClient::historicalNewsEndProtoBuf(const protobuf::HistoricalNewsEnd& historicalNewsEndProto) {}
void TwsClient::wshMetaDataProtoBuf(const protobuf::WshMetaData& wshMetaDataProto) {}
void TwsClient::wshEventDataProtoBuf(const protobuf::WshEventData& wshEventDataProto) {}
void TwsClient::tickNewsProtoBuf(const protobuf::TickNews& tickNewsProto) {}
void TwsClient::scannerParametersProtoBuf(const protobuf::ScannerParameters& scannerParametersProto) {}
void TwsClient::scannerDataProtoBuf(const protobuf::ScannerData& scannerDataProto) {}
void TwsClient::fundamentalsDataProtoBuf(const protobuf::FundamentalsData& fundamentalsDataProto) {}
void TwsClient::pnlProtoBuf(const protobuf::PnL& pnlProto) {}
void TwsClient::pnlSingleProtoBuf(const protobuf::PnLSingle& pnlSingleProto) {}
void TwsClient::receiveFAProtoBuf(const protobuf::ReceiveFA& receiveFAProto) {}
void TwsClient::replaceFAEndProtoBuf(const protobuf::ReplaceFAEnd& replaceFAEndProto) {}
void TwsClient::commissionAndFeesReportProtoBuf(const protobuf::CommissionAndFeesReport& commissionAndFeesReportProto) {}
void TwsClient::historicalScheduleProtoBuf(const protobuf::HistoricalSchedule& historicalScheduleProto) {}
void TwsClient::rerouteMarketDataRequestProtoBuf(const protobuf::RerouteMarketDataRequest& rerouteMarketDataRequestProto) {}
void TwsClient::rerouteMarketDepthRequestProtoBuf(const protobuf::RerouteMarketDepthRequest& rerouteMarketDepthRequestProto) {}
void TwsClient::secDefOptParameterProtoBuf(const protobuf::SecDefOptParameter& secDefOptParameterProto) {}
void TwsClient::secDefOptParameterEndProtoBuf(const protobuf::SecDefOptParameterEnd& secDefOptParameterEndProto) {}
void TwsClient::softDollarTiersProtoBuf(const protobuf::SoftDollarTiers& softDollarTiersProto) {}
void TwsClient::familyCodesProtoBuf(const protobuf::FamilyCodes& familyCodesProto) {}
void TwsClient::symbolSamplesProtoBuf(const protobuf::SymbolSamples& symbolSamplesProto) {}
void TwsClient::smartComponentsProtoBuf(const protobuf::SmartComponents& smartComponentsProto) {}
void TwsClient::marketRuleProtoBuf(const protobuf::MarketRule& marketRuleProto) {}
void TwsClient::userInfoProtoBuf(const protobuf::UserInfo& userInfoProto) {}
void TwsClient::nextValidIdProtoBuf(const protobuf::NextValidId& nextValidIdProto) {}
void TwsClient::currentTimeProtoBuf(const protobuf::CurrentTime& currentTimeProto) {}
void TwsClient::currentTimeInMillisProtoBuf(const protobuf::CurrentTimeInMillis& currentTimeInMillisProto) {}
void TwsClient::verifyMessageApiProtoBuf(const protobuf::VerifyMessageApi& verifyMessageApiProto) {}
void TwsClient::verifyCompletedProtoBuf(const protobuf::VerifyCompleted& verifyCompletedProto) {}
void TwsClient::displayGroupListProtoBuf(const protobuf::DisplayGroupList& displayGroupListProto) {}
void TwsClient::displayGroupUpdatedProtoBuf(const protobuf::DisplayGroupUpdated& displayGroupUpdatedProto) {}
void TwsClient::marketDepthExchangesProtoBuf(const protobuf::MarketDepthExchanges& marketDepthExchangesProto) {}
#endif

*/