program day1;

var 
	input_file : text;
	num : integer;
	occurences : array [0..999] of integer;
	most_common : integer = -1;
	i : integer;
	j : integer;
	res : longint = 1;

begin
	assign(input_file, 'input/day1.txt');
	reset(input_file);
	while not eof(input_file) do
	begin
		readln(input_file, num);
		occurences[num] += 1;
	end;

	for i := 0 to 2 do
	begin
		most_common := -1;
		for j := 0 to 999 do
		begin
			if (most_common = -1) or (occurences[j] > occurences[most_common]) then
				most_common := j;
		end;

		occurences[most_common] := 0;
		writeln(most_common);
		writeln(res, ' * ', most_common, ' = ', res * most_common);
		res := res * most_common;
	end;
	writeln(res);
end.
