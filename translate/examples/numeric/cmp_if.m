function y = cmp_if(a)
% @m2c shape a 3
% @m2c shape y 1
% 比较 + 条件分支：t = a > 2; if t → 1 否则 0（条件为数组时按 MATLAB：全非零才真）
t = a > 2;
if t
  y = 1;
else
  y = 0;
end
end
