#include <eigen3/Eigen/Core>

void rotations()
{
	Eigen::Matrix3f rotation_matrix;
	rotation_matrix = Eigen::AngleAxisf(0.25 * M_PI, Eigen::Vector3f::UnitZ())
		* Eigen::AngleAxisf(0.5 * M_PI, Eigen::Vector3f::UnitY())
		* Eigen::AngleAxisf(0.33 * M_PI, Eigen::Vector3f::UnitX());
	Eigen::Vector3f v(1, 0, 0);
	Eigen::Vector3f v_rotated = rotation_matrix * v;
	std::cout << "Original vector: " << v.transpose() << std::endl;
	std::cout << "Rotated vector: " << v_rotated.transpose() << std::endl;
}