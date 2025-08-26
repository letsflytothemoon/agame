#ifndef __drawbuffer_h__
#define __drawbuffer_h__

template <unsigned int Width, unsigned int Height, class CharT, unsigned int PixelWidth = 1, unsigned int PixelHeight = 1>
class DrawBuffer
{
	CharT* data = new CharT[Height * (Width + 2) + 1];
public:
	DrawBuffer()
	{
		for (unsigned int rowNum = 0; rowNum < Height; ++rowNum)
		{
			data[(rowNum + 1) * (Width + 2) - 2] = '\r';
			data[(rowNum + 1) * (Width + 2) - 1] = '\n';
		}
		data[Height * (Width + 2)] = 0;
	}

	~DrawBuffer()
	{
		delete[] data;
	}

	void Fill(CharT value)
	{
		for (unsigned int rowNum = 0; rowNum < Height; ++rowNum)
			for (unsigned int colNum = 0; colNum < Width; ++colNum)
				data[rowNum * (Width + 2) + colNum] = value;
	}

	void Pset(unsigned int x, unsigned int y, CharT value)
	{
		data[y * (Width + 2) + x] = value;
	}

	void Inc(unsigned int x, unsigned int y)
	{
		++data[y * (Width + 2) + x];
	}

	template <class Stream>
	void Draw(Stream& stream)
	{
		stream << data;
	}

	constexpr unsigned int GetWidth() { return Width; }
	constexpr unsigned int GetHeight() { return Height; }
	constexpr unsigned int GetPixelWidth() { return PixelWidth; }
	constexpr unsigned int GetPixelHeight() { return PixelHeight; }
};



#endif