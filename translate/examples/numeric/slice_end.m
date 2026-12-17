function y = slice_end(x)
% @m2c shape x 4
% @m2c shape y 3
% end 边界切片：x(2:end)（形状已知折成字面量 2:4）
y = x(2:end);
end
