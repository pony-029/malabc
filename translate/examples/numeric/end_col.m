function y = end_col(A)
% @m2c shape A 2,3
% @m2c shape y 2,1
% 列切片 end：A(:, end) → 最后一列
y = A(:, end);
end
