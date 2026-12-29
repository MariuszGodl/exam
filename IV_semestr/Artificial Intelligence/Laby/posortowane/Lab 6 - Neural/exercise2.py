# Classification of points (images) lying on one side of the curve - the decision boundary:
#
#      class 0
#
#                      (4,4) o-------------------------------------
#                           /
#                          /
#                         /
# -----------------------o (1,1)
#
#      class 1
#
#
import matplotlib
from matplotlib import cm
from mpl_toolkits.mplot3d import Axes3D
import matplotlib.pyplot as plt
import numpy as np
import tensorflow as tf

print(tf.__version__)
viridis = matplotlib.colormaps['viridis']
tf.compat.v1.disable_eager_execution()

points = np.array([[0, 2], [1, 2], [2, 3], [4, 5], [5, 5], [0, 0], [3, 2], [4, 3], [6, 3], [7, 3]], dtype=float)
class_labels = np.transpose(np.array([[1, 1, 1, 1, 1, 0, 0, 0, 0, 0]], dtype=float))
# points = np.array([[0, 6], [0, 7], [2, 2], [4, 3], [4, 4], [9, 6], [9, 7], [1, 4], [2, 5], [5, 1], [6, 7], [7, 4], [7, 6], [8, 3]], dtype=float)
# class_labels = np.transpose(np.array([[0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1]], dtype=int))


range_min = np.amin(points, axis=0)  # for plotting
range_max = np.amax(points, axis=0)

ind0 = np.where(class_labels == 0)  # indexes of examples which belong to class 0
ind1 = np.where(class_labels == 1)

line1 = plt.plot(np.transpose(points[ind0[0], 0]), np.transpose(points[ind0[0], 1]), 'ro', label='class 0')
line2 = plt.plot(np.transpose(points[ind1[0], 0]), np.transpose(points[ind1[0], 1]), 'bs', label='class 1')
plt.title("points in 2d plane (close to continue ...)")
plt.xlabel("x1")
plt.ylabel("x2")
plt.legend()
plt.show()

num_of_features = 2
num_of_epochs = 1500
num_to_show = 50
num_hidden = 20
num_output = 1

sess = tf.compat.v1.InteractiveSession()

x = tf.compat.v1.placeholder(tf.float32, shape=[None, num_of_features])  # place for input vectors
y_ = tf.compat.v1.placeholder(tf.float32, shape=[None, num_output])  # place for desired output of ANN

IW = tf.Variable(tf.random.normal([num_of_features, num_hidden]))  # 1-st level weights - trainable version
b1 = tf.Variable(tf.zeros([num_hidden]))  # 1-st level biases -||-
h1 = tf.nn.relu(tf.matmul(x, IW) + b1)  # output values from 1-st level

LW21 = tf.Variable(tf.random.normal([num_hidden, num_output]))  # 2-nd level weights values
b2 = tf.Variable(tf.zeros([num_output]))  # 2-nd level bias values
y = tf.nn.sigmoid(tf.matmul(h1, LW21) + b2)  # output from ANN (single value using sigmoidal act.funct in range (0,1))

my_tensor = tf.constant([[0.0, -1.0, 0.0], [1.0, 1.0, 1.0]], dtype=float)
IW_a = tf.Variable(my_tensor)  # 1st level weights - analytical version
b1_a = tf.Variable(tf.constant([-1.0, 0.0, -4.0], dtype=float))  # 1st level biases - analytical version
h1_a = tf.nn.relu(tf.matmul(x, IW_a) + b1_a)  # Output values from 1st level - analytical version

LW21_a = tf.Variable([[1.0], [1.0], [2.0]])
# 2nd level weights values - analytical version

b2_a = tf.Variable(tf.constant([-1.5], dtype=float))  # 2nd level bias values - analytical version
y_a = tf.nn.sigmoid(tf.matmul(h1_a, LW21_a) + b2_a)  # Output from ANN - analytical version

mean_square_error = tf.math.reduce_mean(tf.reduce_sum((y_ - y) * (y_ - y), axis=[1]))  # MSE loss function
cross_entropy = tf.reduce_mean(-tf.reduce_sum(y_ * tf.compat.v1.log(y) + y * tf.compat.v1.log(y_ + 0.001),
                                              axis=[1]))  # full cross-entropy loss function

train_step = tf.compat.v1.train.GradientDescentOptimizer(0.5).minimize(mean_square_error)
# training method, step value, loss function. You can choose loss function

init = tf.compat.v1.global_variables_initializer()

sess = tf.compat.v1.Session()
sess.run(init)

# the training process:
for epoch in range(num_of_epochs + 1):
    sess.run(train_step, feed_dict={x: points, y_: class_labels})  # ses.run using dictionary with whole training data
    if epoch % num_to_show == 0:
        wrong_prediction = tf.greater(tf.abs(y - y_), 0.5)  # vector of classification errors
        error = tf.reduce_mean(input_tensor=tf.cast(wrong_prediction, tf.float32))  # mean classification error

        print("\nafter " + str(epoch) + " epoch")
        print("MSE error = " + str(sess.run(mean_square_error, feed_dict={x: points, y_: class_labels})))
        # print("Cross Entropy error = " + str(sess.run(cross_entropy, feed_dict={x: points, y_: class_labels})))
        print("training classification error = " + str(sess.run(error, feed_dict={x: points, y_: class_labels})))

line1 = plt.plot(np.transpose(points[ind0[0], 0]), np.transpose(points[ind0[0], 1]), 'ro', label='class 0')
line2 = plt.plot(np.transpose(points[ind1[0], 0]), np.transpose(points[ind1[0], 1]), 'bs', label='class 1')
plt.title("points in 2d plane - decision boundary")
plt.xlabel("x1")
plt.ylabel("x2")
plt.legend()

print(sess.run(IW))
print(sess.run(LW21))
# drawing decision boundary:
X1, X2 = np.meshgrid(np.linspace(-1000000, 1000000, 120), np.linspace(-1000000, 1000000, 120))  # grid of points in 2D plane
P = np.stack((X1.flatten(), X2.flatten()), axis=1)  # points formated for ANN input
Y = sess.run(y_a, feed_dict={x: P})  # ANN outputs for flatten grid  points
Z = np.reshape(Y, X1.shape)  # reshaping to shape of grid
plt.contourf(X1, X2, Z, levels=[0.5, 1.0])  # curve for level=0.5 - a decision boundary, shaded class 1 area
plt.title('analytical method')
plt.show()

line1 = plt.plot(np.transpose(points[ind0[0], 0]), np.transpose(points[ind0[0], 1]), 'ro', label='class 0')
line2 = plt.plot(np.transpose(points[ind1[0], 0]), np.transpose(points[ind1[0], 1]), 'bs', label='class 1')
plt.title("points in 2d plane - decision boundary")
plt.xlabel("x1")
plt.ylabel("x2")
plt.legend()

# drawing decision boundary:
X1, X2 = np.meshgrid(np.linspace(-10, 10, 120), np.linspace(-10, 10, 120))  # grid of points in 2D plane
P = np.stack((X1.flatten(), X2.flatten()), axis=1)  # points formated for ANN input
Y = sess.run(y, feed_dict={x: P})  # ANN outputs for flatten grid  points
ZL = np.reshape(Y, X1.shape)  # reshaping to shape of grid
plt.contourf(X1, X2, ZL, levels=[0.5, 1.0])  # curve for level=0.5 - a decision boundary, shaded class 1 area
plt.title('learning method')
plt.show()

# # drawing 3D mesh:
# fig = plt.figure()
# ax = Axes3D(fig)
# ax.plot_surface(X1, X2, Z, rstride=1, cstride=1, cmap=cm.viridis)
# plt.title('analytical method')
# plt.show()
#
# # drawing 3D mesh:
# fig = plt.figure()
# ax = Axes3D(fig)
# Y = sess.run(y, feed_dict={x: P})  # ANN outputs for flatten grid  points
# Z = np.reshape(Y, X1.shape)
# ax.plot_surface(X1, X2, Z, cmap=cm.jet)
# plt.title('learning method')
# plt.show()
