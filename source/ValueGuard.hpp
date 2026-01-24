#pragma once 

template<typename T>
class ValueGuard
{
public:
	ValueGuard(T& ref) : m_valueRef{ ref }
	{
		m_initialValue = ref;
	}

	~ValueGuard()
	{
		Reset();
	}

	ValueGuard& operator=(const T& tempValue)
	{
		m_valueRef = tempValue;
		return *this;
	}

	void Reset()
	{
		m_valueRef = m_initialValue;
	}

	T* operator->()
	{
		return &m_valueRef;
	}

private:

	T&	m_valueRef;
	T	m_initialValue;

}; // class ValueGuard
