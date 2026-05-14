%:
	@g++ -o bin $*.cpp && ./bin

cp:
	@g++ -o bin *.cpp && ./bin
