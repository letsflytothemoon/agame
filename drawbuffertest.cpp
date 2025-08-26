#include <iostream>
#include <chrono>
#include <thread>
#include "region.h"
#include "drawbuffer.h"
#include "geometry.h"
#include "linqadapters.h"

int main(int argc, char* argv[])
{
	DrawBuffer<12, 12 , char> buffer;
	
	std::list<regions::SimpleRegion> regions
	{
		{
			{1, 1},
			{1, 10},
			{10, 10}
		},
		{
			{1, 1},
			{10, 10},
			{10, 1}
		}
	};

	regions::SimpleRegion region2
	{
		
	};

	buffer.Fill(' ');

	linqxd::Linq(regions).ForEach([&buffer](const regions::SimpleRegion& region)
		{
			for (unsigned int y = region.GetRect().bot; y <= region.GetRect().top; ++y)
				for (unsigned int x = region.GetRect().left; x <= region.GetRect().right; ++x)
				{
					auto enumerator = region.GetEnumerator();


					bool inside = true;

					for (int i = 0; inside && i < enumerator.Count(); ++i)
					{
						geometry::Point2 point = enumerator.Current();
						enumerator.Next();

						With<geometry::Vector2>(
							(enumerator.Current() - point).Clockwise(),
							[&inside, x, y, &point](const geometry::Vector2& v)
							{
								if (v.x + v.y > 0)
								{
									if (v * (geometry::Point2{ (double)x, (double)y } - point) < 0) inside = false;
								}
								else
									if (v * (geometry::Point2{ (double)x, (double)y } - point) <= 0) inside = false;
								
							});
						if (!inside)
							break;
					}

					if (inside)
						buffer.Inc(x, y);
				}
		});

	buffer.Draw(std::cout);

	return 0;
}