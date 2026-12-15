function y = cmp_ops(a)
% @m2c shape a 3
% @m2c shape y 3
% 比较族全覆盖：>= < <= == ~=（`>` 由 cmp_gt.m 覆盖），结果 1.0/0.0
t1 = a >= 2;
t2 = a < 2;
t3 = a <= 2;
t4 = a == 2;
y = a ~= 2;
end
