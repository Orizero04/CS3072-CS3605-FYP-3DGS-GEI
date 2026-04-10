import os
import argparse
import open3d as o3d


def log(message: str) -> None:
    print(message, flush=True)


def ensure_dir(path: str) -> None:
    os.makedirs(path, exist_ok=True)


def cleanup_mesh(mesh: o3d.geometry.TriangleMesh) -> o3d.geometry.TriangleMesh:
    mesh.remove_duplicated_vertices()
    mesh.remove_duplicated_triangles()
    mesh.remove_degenerate_triangles()
    mesh.remove_unreferenced_vertices()
    mesh.remove_non_manifold_edges()
    mesh.compute_vertex_normals()
    return mesh


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate mesh from COLMAP sparse point cloud.")
    parser.add_argument("--input_ply", required=True, help="Path to points3D.ply")
    parser.add_argument("--mesh_dir", required=True, help="Output mesh folder")
    parser.add_argument("--target_faces", type=int, default=10000, help="Target face count")
    args = parser.parse_args()

    raw_dir = os.path.join(args.mesh_dir, "raw")
    collision_dir = os.path.join(args.mesh_dir, "collision")
    ensure_dir(raw_dir)
    ensure_dir(collision_dir)

    raw_mesh_path = os.path.join(raw_dir, "raw_mesh.ply")
    collision_mesh_path = os.path.join(collision_dir, "collision_mesh.ply")

    if not os.path.exists(args.input_ply):
        raise FileNotFoundError(f"Point cloud not found: {args.input_ply}")

    log(f"Loading point cloud: {args.input_ply}")
    pcd = o3d.io.read_point_cloud(args.input_ply)

    if pcd.is_empty():
        raise RuntimeError("Loaded point cloud is empty.")

    log(f"Loaded point cloud with {len(pcd.points)} points")

    log("Estimating normals...")
    pcd.estimate_normals(
        search_param=o3d.geometry.KDTreeSearchParamHybrid(radius=0.1, max_nn=30)
    )
    pcd.normalize_normals()

    log("Running Poisson reconstruction...")
    mesh, densities = o3d.geometry.TriangleMesh.create_from_point_cloud_poisson(
        pcd,
        depth=8
    )

    log("Cropping to point cloud bounds...")
    bbox = pcd.get_axis_aligned_bounding_box()
    mesh = mesh.crop(bbox)

    log("Cleaning raw mesh...")
    mesh = cleanup_mesh(mesh)

    log(f"Saving raw mesh: {raw_mesh_path}")
    o3d.io.write_triangle_mesh(raw_mesh_path, mesh)

    log(f"Decimating to about {args.target_faces} faces...")
    simplified = mesh.simplify_quadric_decimation(args.target_faces)
    simplified = cleanup_mesh(simplified)

    log(f"Saving collision mesh: {collision_mesh_path}")
    o3d.io.write_triangle_mesh(collision_mesh_path, simplified)

    log("Done.")


if __name__ == "__main__":
    main()