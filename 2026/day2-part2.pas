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
	Ch: char;
	Index: integer;
	Counts: array[0..5] of integer;
	FinishPos: integer = 0;
	Distance: integer = 0;
	Color: integer;
	i, j: integer;
begin
	Assign(Prog, 'input/day2.txt');
	Reset(Prog);

	for i := 0 to Length(Colors)-1 do
		Counts[i] := 0;

	while not Eof(Prog) do
	begin
		Read(Prog, Ch);
		Index := ColorToIndex(ch);
		if Index = -1 then
			continue;

		Counts[Index] += 1;
	end;

	WriteLn('Counts');
	for i := 0 to Length(Colors)-1 do
	begin
		WriteLn(Colors[i], ' : ', Counts[i]);
	end;

	WriteLn('Rearranged: ');
	for i := Length(Colors) downto 1 do
	begin
		Color := i mod Length(Colors);
		if Counts[Color] = 0 then
			continue;
		if Color <= FinishPos then
			Distance += Length(Colors) - FinishPos + Color
		else
			Distance += Color - FinishPos;
		Distance += (Counts[Color] - 1) * 6;
		for j := 0 to Counts[Color] do
			Write(Colors[Color]);
		FinishPos := i;
	end;
	WriteLn();
	WriteLn('Total Distance: ', Distance);
end;

begin
	Main()
end.
