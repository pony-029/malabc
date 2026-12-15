function y = cmp_gt(a)
% @m2c shape a 3
% @m2c shape y 3
% 逐元素比较 a > 2：结果 1.0/0.0（与 C 的 `va > vb` 同口径）
y = a > 2;
end
