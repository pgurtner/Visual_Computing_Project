//
// Created by uni on 11/29/26.
//

#include "../../constants.h"
#include "ModelPrinter.h"
#include <glm/gtx/string_cast.hpp>

ModelPrinter::ModelPrinter(const int frame_width, const int frame_height,
                           const cv::Mat &cam_matrix,
                           const cv::_InputOutputArray &dist_coeffs) : frame_width(frame_width),
                                                                       frame_height(frame_height),
                                                                       camera_matrix(cam_matrix),
                                                                       dist_coefficients(dist_coeffs), current_pkmn(0) {
    sift = cv::SIFT::create(2000);
    matcher = cv::BFMatcher::create(cv::NORM_L2);

    // todo the problem is that even with emplace_back, when the capacity of models is reached, memory gets reallocated and that causes problems because destructor or something in ShaderProgram breaks in that case
    // todo solve properly, not by avoiding reallocations :)
    // todo also generally block copies where they are unwanted
    models.reserve(20);

    init_pkmn(
        "images/targets/pkmn/Glumanda_(ME_Black_Star_Promos_038).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0004 Charmander/Pokemon XY/Charmander/Charmander_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Glurak-ex_(Deluxepack-ex_361).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0006 Charizard/Pokemon XY/Charizard/Charizard_ColladaMax.DAE");

    init_pkmn("images/targets/pkmn/Dragoran-ex_(Evoli-Hain_082).png",
              "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0149 Dragonite/Pokemon XY/Dragonite/Dragonite_OpenCollada.DAE");

    init_pkmn(
        "images/targets/pkmn/Mewtu_&_Mew-GX_(Bund_der_Gleichgesinnten_71).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0150 Mewtwo/Pokemon XY/Mewtwo/Mewtwo_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Pikachu_(PROMO-B_001).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0025 Pikachu/Pokemon XY/Pikachu/PikachuF_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Arceus-V_(SWSH_Black_Star_Promos_SWSH306).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (4th Generation) - #0493 Arceus/Pokemon XY/Arceus/Arceus_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Despotar_(Entwicklungen_in_Paldea_222).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (2nd Generation) - #0248 Tyranitar/Pokemon XY/Tyranitar/Tyranitar_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Karpador_&_Wailord-GX_(SM_Black_Star_Promos_SM166).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (3rd Generation) - #0321 Wailord/Pokemon XY/Wailord/Wailord_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Knakrack_C_(DP_Black_Star_Promos_DP46).jpg",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (4th Generation) - #0445 Garchomp/Pokemon XY/Garchomp/GarchompF_OpenCollada.DAE");

    init_pkmn(
        "images/targets/pkmn/Lugia-ex_(Weisheit_von_Meer_und_Himmel_211)_Veraltet.png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (2nd Generation) - #0249 Lugia/Pokemon XY/Lugia/Lugia_ColladaMax.DAE");

    init_pkmn(
        "images/targets/default.png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (2nd Generation) - #0248 Tyranitar/Pokemon XY/Tyranitar/Tyranitar_ColladaMax.DAE");
}

void ModelPrinter::init_pkmn(const std::string &target_path, const std::string &model_path) {
    const cv::Mat ref = cv::imread(target_path, cv::IMREAD_GRAYSCALE);
    if (ref.empty()) {
        throw std::runtime_error("Could not load reference image.");
    }

    target_widths.push_back(static_cast<float>(ref.cols));
    target_heights.push_back(static_cast<float>(ref.rows));

    std::vector<cv::KeyPoint> kps;
    cv::Mat desc;
    sift->detectAndCompute(ref, cv::noArray(), kps, desc);

    // todo make sure that these two calls don't cause any unwanted move semantics issues
    models.emplace_back(model_path);
    feature_matchers.emplace_back(frame_width, frame_height, target_path,
                                  camera_matrix, dist_coefficients);

    keypoints.push_back(kps);
    descriptors.push_back(desc);
}

int ModelPrinter::select_pkmn(const cv::Mat &input_frame) const {
    std::vector<cv::KeyPoint> input_kps;
    cv::Mat input_desc;
    sift->detectAndCompute(input_frame, cv::noArray(), input_kps, input_desc);

    if (input_desc.empty()) {
        // no features in input
        return -2;
    }

    int best_so_far_index = -1;

    // todo find some better metric
    int best_so_far_inlier_count = 0;
    std::vector<std::vector<cv::DMatch> > matches;
    std::vector<cv::Point2f> pts1;
    std::vector<cv::Point2f> pts2;
    std::vector<cv::Point3f> objPts;
    cv::Mat trash1;
    cv::Mat trash2;
    std::vector<int> inliers;
    for (int i = 0; i < models.size(); i++) {
        matches.clear();
        pts1.clear();
        pts2.clear();
        objPts.clear();
        inliers.clear();

        matcher->knnMatch(descriptors[i], input_desc, matches, 2);

        // simple ratio picking
        // todo copied from FeatureMatcher.cpp, somehow reuse this code
        for (const auto &match: matches) {
            if (match.size() < 2) continue;

            if (match[0].distance < 0.8 * match[1].distance) {
                pts1.push_back(keypoints[i][match[0].queryIdx].pt);
                pts2.push_back(input_kps[match[0].trainIdx].pt);
            }
        }

        if (pts1.size() < 4) {
            // too few matches
            continue;
        }

        // todo determine actual physical_width
        const float scale_x = physical_width / target_widths[i];
        const float scale_y = physical_height / target_heights[i];

        for (const auto &p: pts1)
            objPts.push_back({
                p.x * scale_x, // pixel col → metric X
                p.y * scale_y, // pixel row → metric Y
                0.0f // Z = 0 by assumption
            });

        const bool ok = cv::solvePnPRansac(
            objPts, pts2,
            camera_matrix, dist_coefficients,
            trash1, trash2,
            /*useExtrinsicGuess=*/false,
            /*iterationsCount=*/200,
            /*reprojectionError=*/4.0f,
            /*confidence=*/0.99,
            inliers,
            cv::SOLVEPNP_IPPE
        );

        if (!ok) {
            continue;
        }

        if (inliers.size() > best_so_far_inlier_count) {
            best_so_far_inlier_count = inliers.size();
            best_so_far_index = i;
        }
    }
    return best_so_far_index;
}


int ModelPrinter::draw(const cv::Mat &input_frame, const int periodic_counter) {
    if (periodic_counter % 1 == 0) {
        int pkmn_index = select_pkmn(input_frame);
        //std::cout << pkmn_index << std::endl;
        if (pkmn_index < 0) {
            return 1;
        }
        current_pkmn = pkmn_index;
    }

    glm::mat4 mvp;
    const int status = feature_matchers[current_pkmn].compute_mvp(0.0, input_frame, mvp);

    // feature_printer.draw(feature_matcher.kps2, glm::vec4(0.0, 0.0, 0.0, 1.0));
    //feature_printer.draw(feature_matcher.pts2, glm::vec4(1.0, 0.0, 0.0, 1.0));

    if (status != 0) {
        return status;
    }

    glEnable(GL_DEPTH_TEST);

    //std::cout << glm::to_string(mvp) << std::endl;

    models[current_pkmn].draw(mvp);

    return 0;
}
