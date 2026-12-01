program day1;

var 
	input_file : text;
	num : integer;
	occurences : array [0..999] of integer;
	least_common : integer = -1;
	i : integer;
	j : integer;
	res : longint = 1;

begin
	assign(input_file, 'day1-input.txt');
	reset(input_file);
	while not eof(input_file) do
	begin
		readln(input_file, num);
		occurences[num] += 1;
	end;

	for i := 0 to 2 do
	begin
		least_common := -1;
		for j := 0 to 999 do
		begin
			if occurences[j] = 0 then
				continue;
			if (least_common = -1) or (occurences[j] < occurences[least_common]) then
				least_common := j;
		end;

		occurences[least_common] := 0;
		writeln(least_common);
		res := res * least_common;
	end;
	writeln(res);
end.
