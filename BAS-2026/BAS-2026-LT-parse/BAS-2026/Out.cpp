#include "stdafx.h"
#include "Out.h"

#include <sstream>
#include <iostream>
using namespace std;

namespace Out {
	OUT getout(wchar_t outfile[]) {
		OUT out;
		out.streamOut = new std::ofstream;
		out.streamOut->open(outfile, std::ios::binary);
		if (!out.streamOut->is_open())
		{
			delete out.streamOut;
			throw ERROR_THROW(113);
		}

		wcscpy_s(out.outfile, outfile);
		return out;
	}


	void WriteErrorOut(OUT out, Error::ERROR error) {
		stringstream ss;
		ss << "[ÎØÈÁÊÀ " << error.id << " : " << error.message << "; ";
		if (error.inext.line != -1) {
			ss << "ñòðîêà " << error.inext.line << " ïîçèöèÿ " << error.inext.col;
		}
		ss << "]";

		*out.streamOut << ss.str() << endl;
	}


	void WriteInOut(OUT out, In::IN in) {
		*out.streamOut << string((const char*)in.text) << std::endl;
	}


	void WriteString(OUT out, string str) {
		*out.streamOut << str;
	}


	void Close(OUT out) {
		out.streamOut->close();
		delete out.streamOut;
	}
};