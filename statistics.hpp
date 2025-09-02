#include <vector>
#include <limits>

class IStatistics {
public:
	virtual ~IStatistics() {}

	virtual void update(double next) = 0;
	virtual double eval() const = 0;
	virtual const char * name() const = 0;
};

class Min : public IStatistics {
public:
	Min() : m_min{std::numeric_limits<double>::max()} {
	}

	void update(double next) override {
		if (next < m_min) {
			m_min = next;
		}
	}

	double eval() const override {
		return m_min;
	}

	const char * name() const override {
		return "min";
	}

private:
	double m_min;
};

class Max : public IStatistics {
public:
	Max() : m_max{std::numeric_limits<double>::min()} {
	}

	void update(double next) override {
		if (next > m_max) {
			m_max = next;
		}
	}

	double eval() const override {
		return m_max;
	}

	const char * name() const override {
		return "max";
	}

private:
	double m_max;
};

class Mean : public IStatistics {
public:
	Mean() : m_mean{0.}, m_count{0} {
	}

	void update(double next) override {
        double sum = m_mean * m_count;
        sum += next;
        ++m_count;
		m_mean = sum / m_count;
	}

	double eval() const override {
		return m_mean;
	}

	const char * name() const override {
		return "mean";
	}

private:
	double m_mean;
    int    m_count;
};

class Std : public IStatistics {
public:
	Std() : m_data{}, m_mean{}, m_std{0.} {
	}

	void update(double next) override {
        m_mean.update(next);
		m_data.push_back(next);
		double sum = 0;
		double mean = m_mean.eval();
		for (double number : m_data ) {
            double dev = number - mean;
			sum += dev * dev;
		}
		m_std = sqrt(sum / m_data.size());
	}

	double eval() const override {
		return m_std;
	}

	const char * name() const override {
		return "std";
	}

private:
	std::vector<double> m_data;
    Mean                m_mean;
    double              m_std;
};
