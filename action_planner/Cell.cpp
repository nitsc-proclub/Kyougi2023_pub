#include "stdafx.h"
#include "Cell.hpp"

Cell::Cell(Structure s, Territory t, Wall w, int8 m) {
	structure = s;
	territory = t;
	wall = w;
	meister = m;
}
