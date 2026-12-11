#include "stdafx.h"
#include "MFST.h"
#include "Error.h"

#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

int FST_TRACE_n = -1;
char rbuf[205], sbuf[205], lbuf[1024];

namespace MFST
{
	MfstState::MfstState()
	{
		lenta_position = 0;
		nrule = -1;
		nrulechain = -1;
	}

	MfstState::MfstState(
		short pposition,
		MFSTSTSTACK pst,
		short pnrulechain)
	{
		lenta_position = pposition;
		st = pst;
		nrule = -1;
		nrulechain = pnrulechain;
	}

	MfstState::MfstState(
		short pposition,
		MFSTSTSTACK pst,
		short pnrule,
		short pnrulechain)
	{
		lenta_position = pposition;
		st = pst;
		nrule = pnrule;
		nrulechain = pnrulechain;
	}

	Mfst::MfstDiagnosis::MfstDiagnosis()
	{
		lenta_position = -1;
		rc_step = SURPRISE;
		nrule = -1;
		nrule_chain = -1;
	}

	Mfst::MfstDiagnosis::MfstDiagnosis(
		short plenta_position,
		RC_STEP prc_step,
		short pnrule,
		short pnrule_chain)
	{
		lenta_position = plenta_position;
		rc_step = prc_step;
		nrule = pnrule;
		nrule_chain = pnrule_chain;
	}

	Mfst::Mfst(const LT::LexTable& plt, const GRB::Greibach& pgrebach, Log::LOG* plog)
		: lenta(nullptr),
		lenta_position(0),
		nrule(-1),
		nrulechain(-1),
		lenta_size(static_cast<short>(plt.size)),
		grebach(pgrebach),
		lt(plt),
		log(plog)
	{
		lenta = new short[lenta_size];
		for (int k = 0; k < lenta_size; k++) {
			lenta[k] = TS(lt.table[k].lexema[0]);
		}

		st.push(grebach.stbottomT);
		st.push(grebach.startN);
	}

	Mfst::~Mfst()
	{
		if (lenta != nullptr) {
			delete[] lenta;
			lenta = nullptr;
		}
	}

	// ÌÀÃÀÇÈÍÍÛÉ ÀÂÒÎÌÀÒ
	Mfst::RC_STEP Mfst::step()
	{
		RC_STEP rc = SURPRISE;

		if (lenta_position < lenta_size)
		{
			if (ISNS(st.top()))
			{
				GRB::Rule rule;
				if ((nrule = grebach.getRule(st.top(), rule)) >= 0)
				{
					GRB::Rule::Chain chain;
					if ((nrulechain = rule.getNextChain(lenta[lenta_position], chain, nrulechain + 1)) >= 0)
					{
						MFST_TRACE1();
						savestate();
						st.pop();
						push_chain(chain);
						rc = NS_OK;
						MFST_TRACE2();
					}
					else
					{
						MFST_TRACE4("TNS_NORULECHAIN/NS_NORULE");
						savediagnosis(NS_NORULECHAIN);
						rc = reststate() ? NS_NORULECHAIN : NS_NORULE;
					}
				}
				else
				{
					rc = NS_ERROR;
				}
			}
			else if (st.top() == lenta[lenta_position])
			{
				lenta_position++;
				st.pop();
				nrulechain = -1;
				rc = TS_OK;
				MFST_TRACE3();
			}
			else
			{
				MFST_TRACE4("TS_NOK/NS_NORULECHAIN");
				savediagnosis(TS_NOK);
				rc = reststate() ? TS_NOK : NS_NORULE;
			}
		}
		else
		{
			if (st.top() == grebach.stbottomT)
			{
				rc = LENTA_END;
				MFST_TRACE4("LENTA_END");
			}
			else
			{
				MFST_TRACE4("LENTA_END_NOT_EMPTY_STACK");
				savediagnosis(NS_NORULECHAIN);
				rc = reststate() ? NS_NORULECHAIN : NS_NORULE;
			}
		}

		return rc;
	}

	bool Mfst::push_chain(GRB::Rule::Chain chain)
	{
		for (int i = chain.size - 1; i >= 0; i--) {
			st.push(chain.nt[i]);
		}
		return true;
	}

	bool Mfst::savestate()
	{
		storestate.push(MfstState(lenta_position, st, nrule, nrulechain));
		MFST_TRACE6("SAVESTATE:", storestate.size());
		return true;
	}

	bool Mfst::reststate()
	{
		bool rc = false;
		if (rc = (storestate.size() > 0))
		{
			MfstState state = storestate.top();
			lenta_position = state.lenta_position;
			st = state.st;
			nrule = state.nrule;
			nrulechain = state.nrulechain;
			storestate.pop();
			MFST_TRACE5("RESSTATE");
			MFST_TRACE2();
		}
		return rc;
	}

	bool Mfst::savediagnosis(RC_STEP prc_step)
	{
		if (nrule < 0) return false;

		int errId = grebach.getRule(nrule).iderror;

		if (prc_step == TS_NOK && !st.empty() && (st.top() == TS(';') || st.top() == TS('}'))) {
			errId = 601;
		}

		if (errId == 603 && lenta_position < lenta_size) {
			GRBALPHABET cur = lenta[lenta_position];
			if (cur == TS('p') || cur == TS('t') || cur == TS('g') || cur == TS('r') ||
				cur == TS('w') || cur == TS('b') || cur == TS('}') || cur == TS(';') || cur == TS(')')) {
				errId = 601;
			}
		}

		int oldPos = diagnosis[0].lenta_position;

		if (lenta_position > oldPos) {
			diagnosis[0] = MfstDiagnosis(lenta_position, prc_step, nrule, nrulechain);
			diagnosis[0].nrule = errId;
			for (short j = 1; j < MFST_DIAGN_NUMBER; j++) {
				diagnosis[j].lenta_position = -1;
			}
			return true;
		}

		if (lenta_position == oldPos) {
			int oldErrId = diagnosis[0].nrule;
			if (errId > oldErrId) {
				diagnosis[0] = MfstDiagnosis(lenta_position, prc_step, errId, nrulechain);
				return true;
			}
		}

		return false;
	}

	bool Mfst::start()
	{
		bool rc = false;
		RC_STEP rc_step = step();
		while (rc_step == NS_OK || rc_step == NS_NORULECHAIN || rc_step == TS_OK || rc_step == TS_NOK) {
			rc_step = step();
		}

		switch (rc_step)
		{
		case NS_NORULE:
			MFST_TRACE4("-------> NS_NORULE");
			if (log && log->stream) {
				*log->stream << "--------------------------------------------------------------" << endl;
			}
			if (diagnosis[0].lenta_position >= 0) {
				int errid = diagnosis[0].nrule;
				int pos = diagnosis[0].lenta_position;
				int line = (pos < lt.size)
					? lt.table[pos].sn
					: lt.table[lt.size - 1].sn;
				throw ERROR_THROW_LINE(errid, line);
			}
			break;

		case NS_NORULECHAIN:
			MFST_TRACE4("------> NS_NORULECHAIN");
			break;

		case NS_ERROR:
			MFST_TRACE4("------> NS_ERROR");
			break;

		case LENTA_END:
			MFST_TRACE4("-------> NS_LENTA_END");
			if (log && log->stream) {
				*log->stream << "--------------------------------------------------------------" << endl;
				*log->stream << setw(4) << left << "Âñåãî ëåêñåì " << lenta_size
					<< ", Ñèíòàêñè÷åñêèé àíàëèç âûïîëíåí áåç îøèáîê" << endl;
			}
			rc = true;
			break;

		case SURPRISE:
			MFST_TRACE4("------> SURPRISE");
			break;
		}

		return rc;
	}

	char* Mfst::getCSt(char* buf)
	{
		for (int k = (signed)st.size() - 1; k >= 0; --k)
		{
			short p = st.c[k];
			buf[st.size() - 1 - k] = GRB::Rule::Chain::alphabet_to_char(p);
		}
		buf[st.size()] = 0x00;
		return buf;
	}

	char* Mfst::getCLenta(char* buf, short pos, short n)
	{
		short i, k = (pos + n < lenta_size) ? pos + n : lenta_size;
		for (i = pos; i < k; i++) {
			buf[i - pos] = GRB::Rule::Chain::alphabet_to_char(lenta[i]);
		}
		buf[i - pos] = 0x00;
		return buf;
	}

	char* Mfst::getDiagnosis(short n, char* buf)
	{
		char* rc = (char*)"";
		int lpos = -1;
		if (n < MFST_DIAGN_NUMBER && (lpos = diagnosis[n].lenta_position) >= 0)
		{
			int errid = diagnosis[n].nrule;
			Error::ERROR err = Error::geterror(errid);
			int line = (lpos < lt.size)
				? lt.table[lpos].sn
				: lt.table[lt.size - 1].sn;
			sprintf_s(buf, MFST_DIAGN_MAXSIZE, "%d: ñòðîêà %d, %s", err.id, line, err.message);
			rc = buf;
		}
		return rc;
	}

	void Mfst::printrules()
	{
		if (!log || !log->stream) return;

		*log->stream << "== ÄÅÐÅÂÎ ÐÀÇÁÎÐÀ ==" << endl;
		*log->stream << setfill(' ') << endl;
		for (unsigned short i = 0; i < storestate.size(); i++)
		{
			MfstState state = storestate.c[i];
			GRB::Rule& rule = grebach.rules[state.nrule];
			MFST_TRACE7();
		}
		*log->stream << setfill('=') << setw(90) << '=' << endl;
	}
}
