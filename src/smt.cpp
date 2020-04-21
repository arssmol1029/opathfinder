/*
 *	Interfacing with the SMT solver
 *
 *	This file is part of OTAWA
 *	Copyright (c) 2006-2018, IRIT UPS.
 * 
 *	OTAWA is free software; you can redistribute it and/or modify
 *	it under the terms of the GNU General Public License as published by
 *	the Free Software Foundation; either version 2 of the License, or
 *	(at your option) any later version.
 *
 *	OTAWA is distributed in the hope that it will be useful,
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *	GNU General Public License for more details.
 *
 *	You should have received a copy of the GNU General Public License
 *	along with OTAWA; if not, write to the Free Software 
 *	Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "smt.h"
#include "debug.h"

/**
 * @class SMT
 * @author Jordy Ruiz
 * @brief Interface with the SMT solver
 */
SMT::SMT(int flags) : flags(flags) { }

/**
 * @fn Option<Analysis::Path> SMT::seekInfeasiblePaths(const Analysis::State& s);
 * @brief Check the satisfiability of a state
 * @param s State to check
 * @return If unsatisfiable, returns a path, otherwise elm::none
 */
Option<Analysis::Path*> SMT::seekInfeasiblePaths(const Analysis::State& s)
{
#ifdef V1
	// add the constant info to the the list of predicates
	SLList<LabelledPredicate> labelled_preds = s.getLabelledPreds(); // implicit copy
	labelled_preds += s.getConstants().toPredicates(s.getDag());
	
	initialize(labelled_preds);
	ELM_DBGV(1, "Checking path " << s.dumpPath() << ": ")
	if(checkPredSat())
	{
		if(dbg_verbose == DBG_VERBOSE_ALL) cout << color::BGre() << "SAT\n";
		return elm::none;
	}
	if(dbg_verbose == DBG_VERBOSE_ALL) cout << color::BIRed() << "UNSAT\n";

	Analysis::Path *path = new Analysis::Path(); // will be deleted in oracle
	std::basic_string<char> unsat_core_output;
	bool unsat_core_success = retrieveUnsatCore(*path, labelled_preds, unsat_core_output);

	if(!unsat_core_success)
	{
		DBG(color::BIWhi() << "A)" << color::RCol() << " Extracting UNSAT core... " << color::IRed() << "FAILED!");
		DBG("   Using original predicates:")
		for(SLList<LabelledPredicate>::Iterator parse_iter(labelled_preds); parse_iter; parse_iter++)
		{
			if((*parse_iter).pred().isComplete())
			{
				DBG("   * " << (*parse_iter))
				path->addAll((*parse_iter).labels());
			}
		}
	}
	else
	{
		DBG(color::BIWhi() << "A)" << color::RCol() << " Extracting UNSAT core... " << color::IGre() << "SUCCESS!");
		DBG("   UNSAT core: " << unsat_core_output.c_str())
	}

	// printInfeasiblePath(path);
	if(path->isEmpty())
		return elm::none;
	return elm::some(path);
#else
	ASSERTP(false, "v1 SMT solving triggered, but Pathfinder was not built with -D V1");
#endif
}

Option<Analysis::Path*> SMT::seekInfeasiblePathsv2(const Analysis::State& s)
{
	
	//cout << "smt.cpp seekInfeasiblePathsv2 initialize s : "/*<<s.dumpEverything()*/<<endl;
	//cout << "smt.cpp seekInfeasiblePathsv2 initialize s.getLabelledPreds()" << s.getLabelledPreds() << ": "<<endl;
	//cout << "END smt.cpp seekInfeasiblePathsv2 initialize s.getLabelledPreds()"  <<endl;
	initialize(s.getLabelledPreds());
	
	/*
	 * 		<< "--- DUMPING STATE ---" << endl
		<< "  * path= " << dumpPath() << endl
#ifdef V1
		<< "  * constants= " << constants << endl
#endif
		<< "  * labelled_preds= " << labelled_preds << endl
		<< "  * generated_preds= " << generated_preds << endl
		<< "  * lvars= [" << endl << getLocalVariables() << "]" << endl
		<< "  * mem= " << dumpMem() << endl
		<< "\t--- END OF DUMP ---";
		* */
        
	initialize(s.getLocalVariables(), s.getMemoryTable(), s.getDag());
	
	//cout << "checkPredSat" <<endl;
	bool sat =checkPredSat();
	//if (sat) cout << "SMT::seekInfeasiblePathsv2 res sat" <<endl;
	//else cout << "MT::seekInfeasiblePathsv2 res unsat" <<endl;
	ELM_DBGV(1, "Checking path " << s.dumpPath() << ": ")
	//
	//cout << "smt.cpp seekInfeasiblePathsv2 check " << s.dumpPath() << ": "<<endl;

	if(sat)
	{
		if(dbg_verbose == DBG_VERBOSE_ALL) cout << color::BGre() << "SAT\n";
		return elm::none;
	}
	else
	{		 
		if(dbg_verbose == DBG_VERBOSE_ALL) cout << color::BIRed() << "UNSAT\n";

		DBG("   Predicates:")
		for(List<LabelledPredicate>::Iter parse_iter(s.getLabelledPreds()); parse_iter(); parse_iter++)
			if((*parse_iter).pred().isComplete())
				DBG("   * " << (*parse_iter))
		// TODO!! we need to implement labels on memory, and use those to minimize IPs.
		// Also failure case should be the union of all preds, not the full path.
		Analysis::Path *path = new Analysis::Path();
		for(DetailedPath::EdgeIterator iter(s.getDetailedPath()); iter(); iter++){
			path->add(*iter);
		    //cout << "smt.cpp iter " << *iter << ": "<<endl;	

		}
		//cout << "smt.cpp seekInfeasiblePathsv2 initialize s.getLabelledPreds() end " << path << ": "<<endl;	
		return elm::some(path);
	}
}


/**
 * @fn const elm::String SMT::printChosenSolverInfo();
 * @brief Print the name of the solver being used
 * @return Short string containing the name of the solver
 */
const elm::String SMT::printChosenSolverInfo()
{
#ifdef SMT_SOLVER_Z3
	return "z3";
#endif
#ifdef SMT_SOLVER_CVC4
	return "cvc4";
#endif
}


