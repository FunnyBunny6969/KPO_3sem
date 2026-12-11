#pragma once
#include <stack>
#include <fstream>
#include "GRB.h"
#include "LT.h"
#include "Log.h"

#define MFST_TRACE_START() \
	if (log.stream) *log.stream << setw(4) << std::setfill(' ') << left << "Шаг:"\
		<< setw(20) << left << " Правило" \
		<< setw(30) << left << " Входная лента" \
		<< setw(20) << left << " Стек" << endl;

#define MFST_TRACE1() if (this->log->stream) *(this->log->stream) << setw(4) << left << ++FST_TRACE_n << ": "\
					  << setw(20) << left << rule.getCRule(rbuf, nrulechain)\
					  << setw(30) << left << getCLenta(lbuf, lenta_position)\
					  << setw(20) << left << getCSt(sbuf) << endl;

#define MFST_TRACE2() if (this->log->stream) *(this->log->stream) << setw(4) << left << FST_TRACE_n << ": "\
					  << setw(20) << left << " "\
					  << setw(30) << left << getCLenta(lbuf, lenta_position)\
					  << setw(20) << left << getCSt(sbuf) << endl;

#define MFST_TRACE3() if (this->log->stream) *(this->log->stream) << setw(4) << left << ++FST_TRACE_n << ": "\
					  << setw(20) << left << " "\
					  << setw(30) << left << getCLenta(lbuf, lenta_position)\
					  << setw(20) << left << getCSt(sbuf) << endl;

#define MFST_TRACE4(c) if (this->log->stream) *(this->log->stream) << setw(4) << left << ++FST_TRACE_n << ": " \
					  << setw(20) << left << c << endl;

#define MFST_TRACE5(c) if (this->log->stream) *(this->log->stream) << setw(4) << left << FST_TRACE_n << ": " \
					  << setw(20) << left << c << endl;

#define MFST_TRACE6(c, k) if (this->log->stream) *(this->log->stream) << setw(4) << left << FST_TRACE_n \
					  << ": " << setw(20) << left << c << k << endl;

#define MFST_TRACE7() if (this->log->stream) *(this->log->stream) << setw(4) << left << state.lenta_position<< ": "\
					  << setw(20) << left << rule.getCRule(rbuf, state.nrulechain) << endl;

#define MFST_DIAGN_MAXSIZE 2*ERROR_MAXSIZE_MESSAGE
#define MFST_DIAGN_NUMBER 3

class MFSTSTSTACK : public std::stack<short> {
public:
	using std::stack<short>::c;
};

namespace MFST
{
	struct MfstState    // состояние автомата (для сохранения)
	{
		short lenta_position;    // позиция на ленте
		short nrule;			 // номер текущего правила
		short nrulechain;        // номер текущей цепочки, текущего правила
		MFSTSTSTACK st;          // стек автомата

		MfstState();

		MfstState(
			short pposition,      // позиция на ленте
			MFSTSTSTACK pst,      // стек автомата
			short pnrulechain     // номер текущей цепочки, текущего правила
		);

		MfstState(
			short pposition,      // позиция на ленте
			MFSTSTSTACK pst,      // стек автомата
			short pnrule,         // номер текущего правила
			short pnrulechain     // номер текущей цепочки, текущего правила
		);
	};

	class MFSTSTATE : public std::stack<MfstState> {
	public:
		using std::stack<MfstState>::c;
	};

	struct Mfst    // магазинный автомат
	{
		enum RC_STEP {
			NS_OK,                 // шаг выполнен успешно
			NS_NORULE,             // не найдены правило и цепочка, откатиться некуда
			NS_NORULECHAIN,        // не найдена цепочка, состояние восстановлено
			NS_ERROR,              // не найдено правило грамматики
			TS_OK,                 // тек. символ ленты == вершине стека, продвинулась лента, pop стека
			TS_NOK,                // тек. символ ленты != вершине стека, восстановлено состояние
			LENTA_END,             // текущая позиция ленты >= lenta_size
			SURPRISE               // неизвестная ошибка
		};

		struct MfstDiagnosis    // диагностика
		{
			short lenta_position;    // позиция на ленте
			RC_STEP rc_step;         // код завершения шага
			short nrule;             // номер правила
			short nrule_chain;       // номер цепочки правила

			MfstDiagnosis();

			MfstDiagnosis(
				short plenta_position,
				RC_STEP prc_step,
				short pnrule,
				short pnrule_chain
			);
		} diagnosis[MFST_DIAGN_NUMBER];

		GRBALPHABET* lenta;                 // перекодированная (TS/NS) лента
		short lenta_position;               // текущая позиция на ленте
		short nrule;                        // номер текущего правила
		short nrulechain;                   // номер текущей цепочки, текущего правила
		short lenta_size;                   // размер ленты
		const GRB::Greibach& grebach;       // грамматика Грейбах
		const LT::LexTable& lt;             // таблица лексем
		MFSTSTSTACK st;                     // стек автомата
		MFSTSTATE storestate;               // стек для сохранения состояний
		Log::LOG* log;                      // указатель на структуру лога

		Mfst() = delete;
		Mfst(const Mfst&) = delete;
		Mfst& operator=(const Mfst&) = delete;

		Mfst(
			const LT::LexTable& plt,        // таблица лексем
			const GRB::Greibach& pgrebach,  // грамматика Грейбах
			Log::LOG* plog
		);

		char* getCSt(char* buf);
		char* getCLenta(char* buf, short pos, short n = 25);
		char* getDiagnosis(short n, char* buf);
		bool savestate();
		bool reststate();
		bool push_chain(GRB::Rule::Chain chain);
		RC_STEP step();
		bool start();
		bool savediagnosis(RC_STEP pprc_step);
		void printrules();

		~Mfst();
	};
}
