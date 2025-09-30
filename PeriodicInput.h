#pragma once
#include <vector>
#include <string>
#include <sstream>
// MAG 250204 
// Purpose: To allow management of periodic value inputs. Input consists of a value/variable, and an interval.
// Value is sent to controller at specified interval until next time step. Value is recalculated if necessary each time it is sent.
// PeriodicInput is initiated in TestStep structure
class PeriodicInput
{
protected:
	int		varExpression;	// index into VARlist for evaluated variable (source)
	int		period;			// period= -1 indicates not used/configured
	double	mod;
	int		modType;		// -1:not used, 0:+, 1:-, 2:*, 3:/, 4: mod/var (inverse of #3)
	int		varSet;			// indicates VARlist index value is saved to (destination)

public:
	PeriodicInput();// { varExpression = -1; period = 0; mod = 0.0; modType = -1; varSet = -1; };
	
	const int	GetExpressionIndex() { return varExpression; };
	void		SetExpressionIndex(int var) { varExpression = var; };

	const int	GetValueIndex() { return varSet; };
	void		SetValueIndex(int var) { varSet = var; };

	int		GetPeriod() { return period; };
	void	SetPeriod(int var) { period = var; };

	double	GetModValue() { return mod; };
	void	SetModValue(double var) { mod = var; };

	int		GetModType() { return modType; };
	void	SetModType(int var) { if (var < -1) return; if (var > 4) return; modType = var; };

	void	Reset();
	
	// keep this inline?
	PeriodicInput& operator=(const PeriodicInput& other) {
		if (this != &other) { // Prevent self-assignment
			varExpression = other.varExpression;
			period = other.period;
			mod = other.mod;
			modType = other.modType;
			varSet = other.varSet;
		}
		return *this; // Return a reference to the object for chaining
	}
};

