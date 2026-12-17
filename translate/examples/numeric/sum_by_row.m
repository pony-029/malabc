function y = sum_by_row(A)
% @m2c shape A 2,3
% @m2c shape y 2,1
% 按行求和 sum(A,2)：2×3 → 2×1
y = sum(A, 2);
end
