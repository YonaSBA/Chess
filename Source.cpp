#include "Pipe.h"
#include "Engine.h"

int main(void)
{
	Pipe pipe;
	string request;
	char response[2] = { 0 };
	Engine engine = Engine();

	char board[] = "rnbqkbnrpppppppp################################PPPPPPPPRNBQKBNR1";

	if (pipe.connect())
	{
		pipe.sendMessageToGraphics(board);
		request = pipe.getMessageFromGraphics();

		while (request != "quit")
		{
			response[0] = engine.calculateRequest(request) + '0';
			pipe.sendMessageToGraphics(response);
			request = pipe.getMessageFromGraphics();
		}
	}
	
	pipe.close();

	return 0;
}