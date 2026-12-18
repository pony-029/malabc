function y = scalar_cond(a)
% @m2c shape a 3
% @m2c shape y 1
% i64 标量与数组比较混合的复合条件：while (i < 3 && a < 10)
i = 0;
while (i < 3 && a < 10)
  i = i + 1;
end
y = i;
end
