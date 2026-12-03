program day2;

const 
	Colors: array[0..5] of char = ('r', 'o', 'y', 'g', 'b', 'v');

function ColorToIndex(Ch: char): integer;
var
	i : integer;
begin
	ColorToIndex := -1;

	for i := 0 to Length(colors)-1 do
	begin
		if Colors[i] = Ch then
		begin
			ColorToIndex := i;
			break;
		end;
	end;
end;

procedure Main();
var
	Prog: text;
	NextColor: char;
	NextColorPos: integer;
	CurrentPos: integer;
	Sum: integer = 0;
	LastDistance: integer;
begin
	Assign(Prog, 'input/day2.txt');
	Reset(Prog);

	while not Eof(Prog) do
	begin

		Read(Prog, NextColor);
		NextColorPos := ColorToIndex(NextColor);
		if NextColorPos = -1 then
			continue;

		WriteLn('CurrentPos = ', CurrentPos);
		WriteLn('NextColor = ', NextColor);
		WriteLn('NextColorPos = ', NextColorPos);
		if NextColorPos <= CurrentPos then
			LastDistance := Length(Colors) - CurrentPos + NextColorPos
		else
			LastDistance := NextColorPos - CurrentPos;
		CurrentPos := NextColorPos;

		WriteLn(LastDistance);
		Sum += LastDistance;
	end;

	WriteLn(Sum)
end;

begin
	Main()
end.
