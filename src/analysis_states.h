/*
 *	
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
 
#ifndef _ANALYSIS_STATES_H
#define _ANALYSIS_STATES_H

#include "analysis_state.h"
//#include "loop_bound.h"

class Analysis::States : public elm::Lock {
public:
	class Iter;
	inline States() { }
	inline States(int cap) : theStates(cap) { }
	inline States(const elm::Vector<Analysis::State>& state_vector) : theStates(state_vector) { }
	inline States(const States& ss) : theStates(ss.theStates) { }
	// return the unique state, or bottom if none. it is an error to call this when s.count() > 1
	inline const State& one() const { int nb = theStates.count() ; ASSERT(nb <= 1); return nb!=0 ? theStates.first() : bottom; }
	/*	inline const State& one() const {  ASSERT(s.count() <= 1);  if(s) {  return  (s.first());}else {  return bottom; }}*/
 	inline bool isEmpty() const { return theStates.isEmpty(); }
	inline int count() const { return theStates.count(); }
	inline const State& first() const { return theStates.first(); }
	inline State& first() { return theStates[0]; }
	inline const elm::Vector<State>& states() const { return theStates; }
	inline elm::Vector<State>& states() { return theStates; }
	inline void push(const Analysis::State& state) { return theStates.push(state); }
	inline void remove(const Iter& i) { theStates.remove(i); }

	void apply(const States& ss, VarMaker& vm, bool local_sp, bool dbg = true, bool clear_path = false);
	void appliedTo(const State& s, VarMaker& vm);
	void minimize(VarMaker& vm, bool clean) const;
	inline void removeTautologies(void) 			{ 
		
		for(Iter i(this->theStates); i(); i++) {
			theStates[i].removeTautologies();
		}
	 }
	inline void prepareFixPoint(void) 				{ for(Iter i(this->theStates); i(); i++) theStates[i].prepareFixPoint(); }
	void finalizeLoop(OperandIter* n, VarMaker& vm)	{ for(Iter i(this->theStates); i(); i++) theStates[i].finalizeLoop(n, vm); }
	inline void widening(const Operand* n) { ASSERT(theStates.count() <= 1); if(theStates.count() == 1) theStates[0].widening(n); } // needs max one state
	void printLoopBoundOf(const Operand *oi) const;
	void checkForSatisfiableSP() const; //MDM
 
	inline void clearPath() { for(Iter i(this->theStates); i(); i++) theStates[i].clearPath(); }
	inline void resetSP()   { for(Iter i(this->theStates); i(); i++) theStates[i].resetSP(); }
	inline void onCall(SynthBlock* sb)   { for(Iter i(this->theStates); i(); i++) theStates[i].onCall(sb); }
	inline void onReturn(SynthBlock* sb) { for(Iter i(this->theStates); i(); i++) theStates[i].onReturn(sb); }
	inline void onLoopExit (Block* b)    { for(Iter i(this->theStates); i(); i++) theStates[i].onLoopExit(b); }
	// inline void onLoopEntry(Block* b)    { for(Iter i(this->s); i; i++) s[i].onLoopEntry(b); }
	void onLoopExit (Edge* e) {
		Block* h = LOOP_EXIT_EDGE(e);
		for(LoopHeaderIter i(e->source()); i.item() != h; i++) 
			onLoopExit(*i);
		onLoopExit(h);
	}
	
	// inline operator elm::Vector<State>() { return s; }
	inline State& operator[](int i) { return theStates[i]; }
	inline State& operator[](const Iter& i) { return theStates[i]; }
	inline States& operator=(const elm::Vector<State>& sv) {   theStates = sv; return *this; }
	inline States& operator=(const States& ss) {   theStates = ss.theStates; return *this; }
	inline friend io::Output& operator<<(io::Output& out, const States& ss) { 
 		//for(Iter i(ss); i; i++) out =out << ss/*.s[i].dumpEverything()*/<<endl; 
		return out << ss.theStates; };
	inline friend io::Output& operator<<(io::Output& out, const elm::Vector<State> &s) { 
 		for(Iter i(s); i(); i++) out =out << *i/*.dumpEverything()*/<<endl; 
		return out;
	};

	elm::String dump() const {
		elm::String rtn;
		for(Iter i(this->theStates); i(); i++)
			rtn = rtn.concat(i->dumpEverything());
		return rtn;
	};

	class Iter: public elm::Vector<State>::Iter {
	public:
		Iter(const States& ss) : elm::Vector<State>::Iter(ss.theStates) { }
		Iter(const elm::Vector<State>& sv) : elm::Vector<State>::Iter(sv) { }
	};

private:
	elm::Vector<State> theStates;
};

#endif
