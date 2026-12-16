function y = cmp_call(a)
% @m2c shape a 1
% @m2c shape y 1
% 复合条件 + 调用原子：sum(a) > 0 && a > 0（原子由 _cond_side 降级）
if (sum(a) > 0 && a > 0)
  y = 1;
else
  y = 0;
end
end
