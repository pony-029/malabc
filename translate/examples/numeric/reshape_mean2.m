function y = reshape_mean2(a)
% @m2c shape a 4
b = reshape(a(1:4), 2, 2);
y = mean(b, 2);
end
