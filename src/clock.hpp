#pragma once
#include <chrono>
#include "types.hpp"

class Clock
{
	using ClockType = std::chrono::steady_clock;
	using milliseconds = std::chrono::duration<f64, std::milli>;
	public:
		Clock(f64 timePerTick):
		mLast{ClockType::now()},
		mDeltaTime{0.0},
		mTimePerTick{timePerTick}
		{};

		[[nodiscard]] i32 tick() 
		{ 
			namespace chr = std::chrono;
			using namespace std::chrono_literals;
			const auto now{chr::steady_clock::now()};
			const auto elapsedTime{chr::duration_cast<milliseconds>(now - mLast)};

			if (mPaused) return -1;
			mDeltaTime += elapsedTime;
			
			bool timerDone{mDeltaTime >= mTimePerTick};
			i32 ticks{};
			if (timerDone)
			{
				ticks = mDeltaTime / mTimePerTick;
				mDeltaTime -= ticks * mTimePerTick;
			}

			mLast = now;
			return ticks;
		}

		void changeTickTime(f64 timePerTick)
		{
			using namespace std::chrono_literals;
			mTimePerTick = timePerTick * 1ms;
		}


		void reset()
		{
			namespace chr = std::chrono;
			mLast = chr::steady_clock::now();
		}

		void pause()   { mPaused = true; }
		void unpause() { mPaused = false; }

	private:
		ClockType::time_point mLast;
		milliseconds mDeltaTime, mTimePerTick;
		bool mPaused{false};
};
