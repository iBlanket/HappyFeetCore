//
// FILE: PlacementOperators.h
// LANGUAGE: C++
// DATE: 
// 
// IMPLEMENTS:
//  Default placement operators
//
#ifndef _HF_PLACEMENT_DEFAULTS_H
#define _HF_PLACEMENT_DEFAULTS_H

#include "HF/IntegralTypes.h"

//
// operator delete
//
inline void operator delete (_HF::PVoid, _HF::PVoid) noexcept {
	return;
}

//
// operator delete[]
//
inline void operator delete[](_HF::PVoid, _HF::PVoid) noexcept {
	return;
}

//
// operator new
//
inline _HF::PVoid operator new(_HF::USize, _HF::PVoid _Ptr) noexcept {
	return _Ptr;
}

//
// operator new[]
//
inline _HF::PVoid operator new[](_HF::USize, _HF::PVoid _Ptr) noexcept {
	return _Ptr;
}

#endif