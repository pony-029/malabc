function y = hcat2(a, b)
% @m2c shape a 2,2
% @m2c shape b 2,3
% @m2c shape y 2,5
% 水平拼接（2-D）：行数必须相同，列数相加；行主序逐行把 b 的列接在 a 的列后面
y = [a b];
end
