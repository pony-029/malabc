function y = cmp_and(a)
% @m2c shape a 1
% @m2c shape y 1
% 复合条件 &&：标量 a 下按 MATLAB 短路语义（OP-AND 合并后按真值判）
if (a > 2 && a < 5)
  y = 1;
else
  y = 0;
end
end
