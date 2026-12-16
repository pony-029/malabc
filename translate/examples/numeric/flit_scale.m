function y = flit_scale(a)
% @m2c shape a 3
% @m2c shape y 3
% 浮点字面量赋值 b = 0.02 → 1x1 数组；再与向量逐元素乘
b = 0.02;
y = a * b;
end
