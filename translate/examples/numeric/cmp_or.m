function y = cmp_or(a)
% @m2c shape a 1
% @m2c shape y 1
% 复合条件 ||：标量 a 下任一为真即可（OP-OR 合并）
if (a > 2 || a < 5)
  y = 1;
else
  y = 0;
end
end
