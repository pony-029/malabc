function y = cmp_empty(a)
% @m2c shape a 1
% @m2c shape y 1
% 复合条件 + 谓词原子：isempty(a) || a > 0
if (isempty(a) || a > 0)
  y = 1;
else
  y = 0;
end
end
